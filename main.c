#include <stdio.h>
#include <stdlib.h>
#include "fs.h"

int main(void){
    Folder *root = createRoot();
    if(!root){
        fprintf(stderr, "Failed to create root\n");
        return 1;
    }

    Folder *current = root;

    printf("Initial directory:\n");
    printPWD(current);

    /* Create folders at root */
    mkdirFolder(current, "home");
    mkdirFolder(current, "downloads");

    printf("\nRoot contents:\n");
    ls(current);

    /* Navigate using absolute path */
    current = cd(current, "/home");
    printf("\nAfter cd /home:\n");
    printPWD(current);

    /* Create subfolders */
    mkdirFolder(current, "docs");
    mkdirFolder(current, "music");

    printf("\n/home contents:\n");
    ls(current);

    /* Create files */
    createFile(current, "notes.txt");
    createFile(current, "todo.txt");

    /* Write to files using paths */
    writeFile(current, "notes.txt", "This is my first note.");
    writeFile(current, "todo.txt", "1. Finish MEMFS\n2. Push to GitHub");

    /* Read files */
    printf("\nReading files:\n");
    catFile(current, "notes.txt");
    catFile(current, "todo.txt");

    /* Navigate using relative path */
    current = cd(current, "../downloads");
    printf("\nAfter cd ../downloads:\n");
    printPWD(current);

    printf("\nFinal filesystem state:\n");
    ls(current);

    freeFolderRecursive(root);
    return 0;
}