#ifndef VIEW_H
#define VIEW_H

#include "mp3.h"

/*
Name :- Chatta Venkata Narasimha
Batch No :- 26015B
Date :- 15/11/2026
PROJECT :- MP3 TAG READER AND EDITOR

DESCRIPTION :-

    The "MP3 TAG READER AND EDITOR" is a C Language based program used to
read and modify the metadata information stored in MP3 audio files.
The metadata contains details about the audio file such as TITLE, ARTIST,
ALBUM, YEAR, GENRE, and COMMENT.

    In this project, we use ID3v2.3.0 TAG format to read and edit the
MP3 file details. The program provides command-line options to perform
the following operations:

    1. View MP3 tags
    2. Edit MP3 tags
    3. Display help information

    The VIEW option allows the user to display the existing metadata
details of an MP3 file, such as TITLE, ARTIST, ALBUM, YEAR, GENRE,
and COMMENT.

    The EDIT option allows the user to modify the existing metadata
details of an MP3 file. The user can select the required field using
command-line options:

        -t : Edit Title
        -a : Edit Artist
        -A : Edit Album
        -y : Edit Year
        -g : Edit Genre
        -c : Edit Comment

    The program uses command-line arguments to identify the operation
and the MP3 file name. Before performing the operation, the program
checks whether the given file is valid and whether it contains an
ID3 tag.

    While editing, the program reads the existing ID3 tag information
and updates the selected frame with the new value. It uses a temporary
file to write the modified tag information and preserves the original
audio data. The updated information is then saved back to the MP3 file.

    The program uses FILE HANDLING to read and write MP3 files in
binary mode. It also uses DYNAMIC MEMORY ALLOCATION to handle tag
and frame data. The ID3v2.3.0 frame information is processed using
its frame identifiers and sizes.

    This project demonstrates important C programming concepts such as
STRUCTURES, ARRAYS, POINTERS, FUNCTIONS, STRINGS, FILE HANDLING,
COMMAND-LINE ARGUMENTS, DYNAMIC MEMORY ALLOCATION, BINARY FILE
PROCESSING, and ID3 TAG MANIPULATION.
*/

void view_tags(const char *filename);
int validate_mp3_file(const char *filename);

#endif
