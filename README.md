# MP3 Tag Reader and Editor

## Project Overview

The MP3 Tag Reader and Editor is a menu-driven application developed using C programming. It is designed to read, display, and modify metadata (ID3 tags) stored in MP3 audio files.

The application supports viewing existing MP3 metadata and editing selected tag information such as song title, artist name, album name, year, genre, and comments.

## Features

### 1. View MP3 Tags
- Reads metadata from an MP3 file.
- Extracts ID3 tag information.
- Displays the available metadata in a structured format.
- Supports viewing the following fields:
  - Song Title
  - Artist Name
  - Album Name
  - Year
  - Genre
  - Comments

### 2. Edit MP3 Tags
- Allows users to modify existing MP3 metadata.
- Updates selected tag information.
- Saves the modified information into the MP3 file.

### 3. User-Friendly Menu
- Menu-driven interface.
- Provides options to view and edit MP3 tags.
- Allows users to exit the application.

## Technologies Used

- **Programming Language:** C
- **File Handling:** File operations using `fopen()`, `fread()`, `fwrite()`, `fseek()`, and `fclose()`.
- **Concepts:** Structures, Pointers, String Manipulation, Command-Line Arguments, and Dynamic Memory Management (if implemented).

## Project Structure

```text
MP3_TAG_READER/
│
├── main.c
├── mp3.h
├── view.c
├── view.h
├── edit.c
├── edit.h
├── song.mp3
└── README.md
```

## Compilation

Compile the project using GCC:

```bash
gcc main.c view.c edit.c -o mp3_reader
```

## Execution

```bash
./mp3_reader
```

## Learning Outcomes

- Gained practical experience in C programming.
- Understood file handling and binary file operations.
- Improved knowledge of structures and pointers.
- Learned how to read and modify MP3 metadata.
- Improved problem-solving and debugging skills.

## Author

**Chatta Venkata Narasimha**

GitHub: [chattavenkat](https://github.com/chattavenkat)

Project Repository: [MP3 Tag Reader](https://github.com/chattavenkat/MP3-Tag-Reader)

