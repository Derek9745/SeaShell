// gcc shell.c ./lib/linenoise.c -o shell

//shell implements what is called a REPL
//read
//eval
//print
//loop
//She sells C shells
//add features for matrix multiplication
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <stdio.h>
#include <sys/stat.h>
#include <direct.h>
#include <io.h>
#include <time.h>
#include <unistd.h>

#define PROMPT "$ "
#define HISTORY_LENGTH 1024
#define BUFFER_SIZE 256

HANDLE hFind = INVALID_HANDLE_VALUE;
WIN32_FIND_DATA ffd;

void listDirectories();
void makedir();
void checkFile();
void runloop();
int tokenize(char *line);
char *line_read(char *buffer);
void printDelay(char *delayBuffer);
int main(int argc, char *argv[]) {
   runloop();

   return EXIT_SUCCESS;
}

//mainloop
void runloop() {
    char *line;
    char buffer[BUFFER_SIZE];
    char delayBuffer[BUFFER_SIZE];
    char path[256];

    int status = 1;
   do {
         GetCurrentDirectory(sizeof(path),path);
         printf("%s>",path);
         line = line_read(buffer);
         printf("Echo> ");
         printDelay(line);
         tokenize(line);
   }
   while (status);
}


//read input
char *line_read(char *buffer) {
    fgets(buffer,BUFFER_SIZE,stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    return buffer;
}

//tokenizer
int tokenize(char *line) {
    char delimiter[] = " ";
    char* args[100];
    int i = 0;
    char *token = strtok(line, delimiter);

    // Continue upto the last token
    while (token != NULL) {
        args[i++] = token;
        // Pass NULL to get next token
        token = strtok(NULL, delimiter);
    }

    if (args[0] == NULL || args[0]=="\n") {
        printDelay("Invalid Command - empty input");
    }
    else if (strcmp(args[0],"cd")==0) {
        char* filepath;
        if (args[1] == NULL) {
            return 0;
        }
            filepath = args[1];
            if (access(filepath, F_OK) == 0) {
                SetCurrentDirectory(filepath);
            } else {
                printDelay("File does not exist\n");
            }
    }
    else if (strcmp(args[0],"ls")==0) {
        listDirectories();
    }

    else if (strcmp(args[0],"pwd")==0) {
        char path[BUFFER_SIZE];
        DWORD length = GetCurrentDirectory(sizeof(path),path);
        printf("Current Directory: %s\n",path);
    }

    else if (strcmp(args[0], "mkdir")==0) {
        char path[BUFFER_SIZE];//create a buffer for directory path
        if (strlen(args[1])<BUFFER_SIZE) {//check that input is not too long
            const char* directoryName = args[1]; //assign 2nd input to buffer
            checkFile(directoryName);//check that directory name exists or not
            DWORD attributes = GetFileAttributesA(directoryName);//check to make sure directory is valid
            if (attributes != INVALID_FILE_ATTRIBUTES) {
                _mkdir(directoryName);
                printf("Created folder %s in \n", directoryName);
            }
        }
        else {
            printf("Buffer too small for current path\n");
        }
        return 0;
    }
    printDelay("Unrecognized Input");
    return 0;
}


void checkFile(char* fileName){
    struct stat myFile;
    if (stat(fileName, &myFile) < 0)
    {
        // Doesn't exist

    }
    else if (!S_ISDIR(myFile.st_mode))
    {
        // Exists but is not a directory
        printf("%s is not a valid directory path\n",fileName);
    }
}

void listDirectories() {
    char sPath[2048];
    char dirSearch[] = "*";
    hFind = FindFirstFile(dirSearch, &ffd);
    if (hFind == INVALID_HANDLE_VALUE) {
        printf("Invalid file handle");
    }

    do {
        if (strcmp(ffd.cFileName, ".") == 0 && strcmp(ffd.cFileName, "..") == 0)
                continue;

        printf("%s%s\n",
            (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? "[DIR] " : "      ",ffd.cFileName);

    }while (FindNextFile(hFind, &ffd) != 0);

            FindClose(hFind);
}

void printDelay(char* delayBuffer) {
    for (int i = 0;i<strlen(delayBuffer);i++) {
        //add delay here
        printf("%c",delayBuffer[i]);
        fflush(stdout);
        Sleep(100);
    }



    printf("\n");



}
