#include "edit.h"
#include "view.h"

static unsigned int sync_size(unsigned char *p)
{
    return ((unsigned int)(p[0] & 0x7F) << 21) |
           ((unsigned int)(p[1] & 0x7F) << 14) |
           ((unsigned int)(p[2] & 0x7F) << 7) |
           (unsigned int)(p[3] & 0x7F);
}

static void write_synchsafe(unsigned char *p, unsigned int size)
{
    p[0] = (size >> 21) & 0x7F;
    p[1] = (size >> 14) & 0x7F;
    p[2] = (size >> 7) & 0x7F;
    p[3] = size & 0x7F;
}

static int write_frame(FILE *out, const char *id, const unsigned char *data, unsigned int size)
{
    unsigned char frame_header[10] = {0};

    memcpy(frame_header, id, 4);

    /* ID3v2.3 frame size is big-endian */
    frame_header[4] = (size >> 24) & 0xFF;
    frame_header[5] = (size >> 16) & 0xFF;
    frame_header[6] = (size >> 8) & 0xFF;
    frame_header[7] = size & 0xFF;

    if (fwrite(frame_header, 1, 10, out) != 10)
        return 0;

    if (fwrite(data, 1, size, out) != size)
        return 0;

    return 1;
}

static int write_new_frame(FILE *out, const char *frame_id,
                           const char *new_value)
{
    unsigned int len;
    unsigned char *data;

    if (strcmp(frame_id, "COMM") == 0)
    {
        /*
         * COMM:
         * Encoding  = 1 byte
         * Language  = 3 bytes
         * Description terminator = 1 byte
         * Comment text
         */
        len = strlen(new_value) + 5;
        data = calloc(len, 1);

        if (data == NULL)
            return 0;

        data[0] = 0;
        memcpy(data + 1, "eng", 3);
        data[4] = 0;
        memcpy(data + 5, new_value, strlen(new_value));
    }
    else
    {
        /*
         * Text frame:
         * Encoding = 1 byte
         * Text value
         */
        len = strlen(new_value) + 1;
        data = calloc(len, 1);

        if (data == NULL)
            return 0;

        data[0] = 0;
        memcpy(data + 1, new_value, strlen(new_value));
    }

    int result = write_frame(out, frame_id, data, len);

    free(data);
    return result;
}

void edit_tags(const char *filename,
               const char *option,
               const char *new_value)
{
    const char *frame_id = NULL;

    /* Identify frame */
    if (strcmp(option, "-t") == 0)
        frame_id = "TIT2";

    else if (strcmp(option, "-a") == 0)
        frame_id = "TPE1";

    else if (strcmp(option, "-A") == 0)
        frame_id = "TALB";

    else if (strcmp(option, "-y") == 0)
        frame_id = "TYER";

    else if (strcmp(option, "-g") == 0)
        frame_id = "TCON";

    else if (strcmp(option, "-c") == 0)
        frame_id = "COMM";

    else
    {
        printf("ERROR: Invalid edit option\n");
        return;
    }

    if (new_value == NULL || strlen(new_value) == 0 ||
        strchr(new_value, '\n') != NULL ||
        strchr(new_value, '\r') != NULL)
    {
        printf("ERROR: Invalid tag value\n");
        return;
    }

    FILE *in = fopen(filename, "rb");

    if (in == NULL)
    {
        printf("ERROR: Cannot open input file\n");
        return;
    }

    unsigned char header[10];

    if (fread(header, 1, 10, in) != 10 ||
        memcmp(header, "ID3", 3) != 0 ||
        header[3] != 3 || header[4] != 0)
    {
        printf("ERROR: Only ID3v2.3.0 files are supported\n");
        fclose(in);
        return;
    }

    /* Reject unsupported flags */
    if (header[5] & 0xC0)
    {
        printf("ERROR: Unsupported ID3 header flags\n");
        fclose(in);
        return;
    }

    unsigned int tag_size = sync_size(header + 6);

    unsigned char *tag = malloc(tag_size == 0 ? 1 : tag_size);

    if (tag == NULL)
    {
        printf("ERROR: Memory allocation failed\n");
        fclose(in);
        return;
    }

    if (fread(tag, 1, tag_size, in) != tag_size)
    {
        printf("ERROR: Cannot read ID3 tag\n");
        free(tag);
        fclose(in);
        return;
    }

    FILE *out = fopen("temp.mp3", "wb");

    if (out == NULL)
    {
        printf("ERROR: Cannot create temporary file\n");
        free(tag);
        fclose(in);
        return;
    }

    /* Write temporary ID3 header */
    if (fwrite(header, 1, 10, out) != 10)
        goto error;

    unsigned int pos = 0;
    int replaced = 0;

    /* Read existing frames */
    while (pos + 10 <= tag_size)
    {
        /* Padding starts */
        if (tag[pos] == 0)
            break;

        char id[5] = {0};
        memcpy(id, tag + pos, 4);

        unsigned int size =
            ((unsigned int)tag[pos + 4] << 24) |
            ((unsigned int)tag[pos + 5] << 16) |
            ((unsigned int)tag[pos + 6] << 8) |
            (unsigned int)tag[pos + 7];

        /* Validate frame size */
        if (size > tag_size - pos - 10)
        {
            printf("ERROR: Invalid frame size in %s\n", id);
            goto error;
        }

        /* Replace matching frame */
        if (strcmp(id, frame_id) == 0)
        {
            if (!replaced)
            {
                if (!write_new_frame(out, frame_id, new_value))
                    goto error;

                replaced = 1;
            }
        }
        else
        {
            /* Preserve other frames */
            if (fwrite(tag + pos, 1, 10 + size, out) != 10 + size)
                goto error;
        }

        pos += 10 + size;
    }

    /* Add frame if it does not exist */
    if (!replaced)
    {
        if (!write_new_frame(out, frame_id, new_value))
            goto error;
    }

    /* Preserve remaining padding */
    if (pos < tag_size)
    {
        unsigned int padding = tag_size - pos;

        unsigned char *zeros = calloc(padding, 1);

        if (zeros == NULL)
            goto error;

        if (fwrite(zeros, 1, padding, out) != padding)
        {
            free(zeros);
            goto error;
        }

        free(zeros);
    }

    /* Update ID3 tag size */
    {
        long end = ftell(out);

        if (end < 10 ||
            (unsigned long)(end - 10) > 0x0FFFFFFF)
            goto error;

        write_synchsafe(header + 6,
                        (unsigned int)(end - 10));

        if (fseek(out, 0, SEEK_SET) != 0)
            goto error;

        if (fwrite(header, 1, 10, out) != 10)
            goto error;

        /* Move to end before copying audio */
        if (fseek(out, 0, SEEK_END) != 0)
            goto error;
    }

    /* Move input pointer to audio data */
    if (fseek(in, 10 + tag_size, SEEK_SET) != 0)
        goto error;

    /* Copy original audio data */
    {
        unsigned char buffer[4096];
        size_t bytes;

        while ((bytes = fread(buffer, 1, sizeof(buffer), in)) > 0)
        {
            if (fwrite(buffer, 1, bytes, out) != bytes)
                goto error;
        }

        if (ferror(in))
            goto error;
    }

    if (fclose(out) != 0)
    {
        out = NULL;
        goto error;
    }

    out = NULL;

    fclose(in);
    in = NULL;

    free(tag);
    tag = NULL;

    /* Replace original file */
    if (rename("temp.mp3", filename) != 0)
    {
        printf("ERROR: Unable to replace original file\n");
        remove("temp.mp3");
        return;
    }

    printf("SUCCESS: MP3 tag updated successfully\n");
    return;

error:

    printf("ERROR: Editing failed\n");

    if (out != NULL)
        fclose(out);

    if (in != NULL)
        fclose(in);

    free(tag);
    remove("temp.mp3");
}
