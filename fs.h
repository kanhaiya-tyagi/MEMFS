#ifndef FS_H
#define FS_H

#include <time.h>

// File's structure and functions

typedef struct File{
    char name[100];
    char *content;
    size_t size;
    time_t createdAt;
    time_t modifiedAt;
    struct File *next;
} File;




// Folder's structure and functions

typedef struct Folder {
    char name[100];
    struct Folder *parent;
    struct Folder *subFolder;
    struct Folder *next;
    File *files;
    time_t createdAt;
    time_t modifiedAt;
} Folder;



File *createFile(Folder *parent, const char *name);

int writeFile(Folder *current, const char *filename, const char *content);

int catFile(Folder *current, const char *path);

Folder *resolveFolderPath(Folder *cwd, const char *path);

File *resolveFilePath(Folder *cwd, const char *path);


Folder *createFolder(const char *name, Folder *parent);

Folder *createRoot(void);

Folder *mkdirFolder(Folder *parent, const char *name);

Folder *cd(Folder *current, const char *path);

void ls(const Folder *current);

void printPWD(const Folder *current);



// Free Memory

void freeFolderRecursive(Folder *f);

#endif