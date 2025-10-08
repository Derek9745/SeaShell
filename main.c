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
        char path[256];
        DWORD length = GetCurrentDirectory(sizeof(path),path);
        printf("Current Directory: %s\n",path);
    }
    else if (strcmp(args[0], "mkDir")==0) {


    }
    else {
        printf("Command not recognized");
        return 0;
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
            if (strcmp(ffd.cFileName, ".") != 0 && strcmp(ffd.cFileName, "..") != 0) {
                printf("%s\n", ffd.cFileName);
            }
        }
    }
    while ((FindNextFile(hFind, &ffd) != 0));
    FindClose(hFind);
}
