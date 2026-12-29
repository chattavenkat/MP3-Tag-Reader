#include "mp3.h"
#include "view.h"
#include "edit.h"

int main(int argc, char *argv[]){
    if (argc < 3){
        printf("ERROR: Invalid arguments\n");
        printf("\nUsage:\n");
        printf("./a.out -v file.mp3\n");
        printf("./a.out -e -t NewTitle file.mp3\n");
        return 1;
    }

    if (strcmp(argv[1], "-v") == 0){
        if (argc != 3){
            printf("ERROR: Usage ./a.out -v file.mp3\n");
            return 1;
        }

        view_tags(argv[2]);
    }else if (strcmp(argv[1], "-e") == 0){
        if (argc != 5){
            printf("ERROR: Usage ./a.out -e -t value file.mp3\n");
            return 1;
        }

        edit_tags(argv[4], argv[2], argv[3]);
    }else if (strcmp(argv[1], "--help") == 0){
        printf("MP3 TAG READER AND EDITOR\n");
        printf("-v : View MP3 tags\n");
        printf("-e : Edit MP3 tags\n");
        printf("-t : Title\n");
        printf("-a : Artist\n");
        printf("-A : Album\n");
        printf("-y : Year\n");
        printf("-g : Genre\n");
        printf("-c : Comment\n");
    }else{
        printf("ERROR: Invalid operation\n");
    }

    return 0;
}
