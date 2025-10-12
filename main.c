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
#include <dirent.h>
#include <io.h>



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

int main(int argc, char *argv[]) {
   runloop();

   return EXIT_SUCCESS;
}

//mainloop
void runloop() {
    char *line;
    char buffer[BUFFER_SIZE];
    char path[256];

    int status = 1;
   do {
         GetCurrentDirectory(sizeof(path),path);
         printf("%s>",path);
         line = line_read(buffer);
         printf("Echo> %s\n", line);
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
    char* token;
    char* args[100];
    int i = 0;
    char* filepath;

    token = strtok(line, delimiter);

    // Continue upto the last token
    while (token != NULL) {
        //printf("Token: %s\n", token);
        args[i++] = token;
        // Pass NULL to get next token
        token = strtok(NULL, delimiter);
    }

    if (args[0] == NULL) {
        printf("Invalid Command");
    }
    else if (strcmp(args[0],"cd")==0) {
        filepath = args[1];
        if (access(filepath, F_OK) == 0) {
            SetCurrentDirectory(filepath);
        } else {
            printf("File does not exist\n");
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
        //check that input is not too long
        if (strlen(args[1])<BUFFER_SIZE) {
            const char* directoryName = args[1]; //assign 2nd input to buffer
            checkFile(directoryName);//check that directory name exists or not
            DWORD attributes = GetFileAttributesA(directoryName);//check to make sure directory is valid
            if (attributes != INVALID_FILE_ATTRIBUTES) {
                mkdir(directoryName);
                printf("Created folder %s in \n", directoryName);
            }
        }
        else {
            printf("Buffer too small for current path\n");
        }

        return 0;
    }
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
        if (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (strcmp(ffd.cFileName, ".") == 0 && strcmp(ffd.cFileName, "..") == 0) {
                continue;
            }
        }
    }
    while ((FindNextFile(hFind, &ffd) != 0));
    FindClose(hFind);
}
