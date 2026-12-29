#include "view.h"

static unsigned int read_synchsafe(unsigned char *p)
{
    return ((unsigned int)(p[0] & 0x7F) << 21) |
           ((unsigned int)(p[1] & 0x7F) << 14) |
           ((unsigned int)(p[2] & 0x7F) << 7) |
           (unsigned int)(p[3] & 0x7F);
}

int validate_mp3_file(const char *filename)
{
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL){
        printf("ERROR: Unable to open file\n");
        return 0;
    }
    unsigned char header[10];

    int valid = (fread(header, 1, 10, fp) == 10 && memcmp(header, "ID3", 3) == 0);
    fclose(fp);
    return valid;
}

void view_tags(const char *filename)
{
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL){
        printf("ERROR: Unable to open file\n");
        return;
    }
    unsigned char header[10];

    if (fread(header, 1, 10, fp) != 10 || memcmp(header, "ID3", 3) != 0){
        printf("ERROR: Invalid ID3 MP3 file\n");
        fclose(fp);
        return;
    }

    if (header[3] != 3 || header[4] != 0)
    {
        printf("ERROR: Only ID3v2.3.0 is supported\n");
        fclose(fp);
        return;
    }

    /* Extended header and unsynchronisation are not supported */
    if (header[5] & 0xC0)
    {
        printf("ERROR: Unsupported ID3 header flags\n");
        fclose(fp);
        return;
    }

    unsigned int tag_size = read_synchsafe(header + 6);
    unsigned int consumed = 0;

    printf("\n========== MP3 TAG DETAILS ==========\n");

    while (consumed < tag_size)
    {
        unsigned char frame_header[10];

        if (tag_size - consumed < 10)
            break;

        if (fread(frame_header, 1, 10, fp) != 10)
            break;

        consumed += 10;

        /* Padding starts when frame ID is zero */
        if (frame_header[0] == 0)
            break;

        char frame_id[5] = {0};
        memcpy(frame_id, frame_header, 4);

        unsigned int size =
            ((unsigned int)frame_header[4] << 24) |
            ((unsigned int)frame_header[5] << 16) |
            ((unsigned int)frame_header[6] << 8) |
            (unsigned int)frame_header[7];

        if (size > tag_size - consumed)
        {
            printf("ERROR: Invalid frame size: %s (size=%u)\n",
                   frame_id, size);
            break;
        }

        if (size == 0)
            continue;

        unsigned char *data = malloc(size + 1);

        if (data == NULL)
        {
            printf("ERROR: Memory allocation failed\n");
            break;
        }

        if (fread(data, 1, size, fp) != size)
        {
            free(data);
            break;
        }

        consumed += size;
        data[size] = '\0';

        if (strcmp(frame_id, "COMM") == 0 && size >= 5)
        {
            /* COMM: encoding(1) + language(3) + description + text */
            unsigned int pos = 4;

            while (pos < size && data[pos] != '\0')
                pos++;

            if (pos < size)
                pos++;

            if (pos < size &&
                (data[0] == 0 || data[0] == 3))
            {
                printf("Comment : %s\n", data + pos);
            }
        }
        else if (size >= 1 &&
                 (data[0] == 0 || data[0] == 3))
        {
            char *value = (char *)(data + 1);

            if (strcmp(frame_id, "TIT2") == 0)
                printf("Title   : %s\n", value);

            else if (strcmp(frame_id, "TPE1") == 0)
                printf("Artist  : %s\n", value);

            else if (strcmp(frame_id, "TALB") == 0)
                printf("Album   : %s\n", value);

            else if (strcmp(frame_id, "TYER") == 0)
                printf("Year    : %s\n", value);

            else if (strcmp(frame_id, "TCON") == 0)
                printf("Genre   : %s\n", value);
        }

        free(data);
    }

    printf("=====================================\n");

    fclose(fp);
}
