#include "fs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

Folder *resolveFolderPath(Folder *cwd, const char *path){
    if(!cwd || !path) return NULL;

    Folder *current;

    if(path[0] == '/'){
        current = cwd;

        while(current->parent)
            current = current->parent;
    } else current = cwd;

    char buffer[256];
    strncpy(buffer, path, sizeof(buffer)-1);
    buffer[sizeof(buffer)-1] = '\0';

    char *saveptr;
    char *token = __strtok_r(buffer, "/", &saveptr);
    while(token){
        if(token[0] == '\0'){
            token = __strtok_r(NULL, "/", &saveptr);
            continue;
        }

        if(strcmp(token, ".")==0);
        else if(strcmp(token, "..")==0){
            if(current->parent) 
                current = current->parent;
        }
        else {
            Folder *child = current->subFolder;
            while(child && strcmp(token, child->name)!=0){
                child = child->next;
            }
            if(!child) return NULL;

            current = child;
        }

        token = __strtok_r(NULL, "/", &saveptr);
    }

    return current;
}

File *resolveFilePath(Folder *cwd, const char *path){
    if(!cwd || !path){
        return NULL;
    }

    char buffer[256];
    strncpy(buffer, path, sizeof(buffer)-1);
    buffer[sizeof(buffer)-1] = '\0';

    char *lastslash = strrchr(buffer, '/');

    Folder *parent;
    char *filename;

    if(lastslash){
        if(lastslash==buffer){
            parent = resolveFolderPath(cwd, "/");
        } else {
            *lastslash = '\0';
            parent = resolveFolderPath(cwd, buffer);
        }

        filename = lastslash + 1;
    } else {
        parent = cwd;
        filename = buffer;
    }

    if(!parent || filename[0] == '\0'){
        return NULL;
    }

    File *file = parent->files;
    while(file){
        if(strcmp(file->name, filename)==0){
            return file;
        }

        file = file->next;
    }

    return NULL;
}

File *createFile(Folder *parent, const char *name){
    if(!parent || !name || name[0]=='\0')
        return NULL;

    File *temp = parent->files;
    while(temp){
        if(strcmp(temp->name, name)==0){
            printf("touch: cannot create file %s: already exists.\n", name);
            return NULL;
        }

        temp = temp->next;
    }

    File *f = malloc(sizeof(File));
    if(!f){
        fprintf(stderr, "memory allocation failed for file '%s'\n", name);
        return NULL;
    }

    strncpy(f->name, name, sizeof(f->name)-1);
    f->name[sizeof(f->name)-1] = '\0';

    f->content = NULL;
    f->size = 0;
    f->createdAt = time(NULL);
    f->modifiedAt = f->createdAt;

    f->next = parent->files;
    parent->files = f;

    parent->modifiedAt = time(NULL);

    return f;    
}

int writeFile(Folder *current, const char *path, const char *content){
    if(!current || !path || !content) return -1;

    File *temp = resolveFilePath(current, path);

    if(!temp){
        printf("write: file not found: %s\n", path);
        return -1;
    }

    free(temp->content);

    size_t len = strlen(content);
    temp->content = malloc(len+1);
    if(!temp->content){
        fprintf(stderr, "Memory allocation failed for '%s'\n", path);
        temp->size = 0;
        return -1;
    }

    strcpy(temp->content, content);
    temp->size = len;
    temp->modifiedAt = time(NULL);

    return 0;
}

int catFile(Folder *current, const char *path){
    if(!current || !path)
        return -1;

    File *file = resolveFilePath(current, path);

    if(!file){
        printf("cat: file not found: %s\n", path);
        return -1;
    }

    if(file->content){
        printf("%s\n", file->content);
    }

    return 0;
}

Folder *createFolder(const char *name, Folder *parent){
    Folder *f = malloc(sizeof(Folder));
    if(!f) return NULL;

    strncpy(f->name, name ? name : "", sizeof(f->name)-1);
    f->name[sizeof(f->name)-1] = '\0';

    f->parent = parent;
    f->subFolder = NULL;
    f->next = NULL;
    f->files = NULL;
    f->createdAt = time(NULL);
    f->modifiedAt = f->createdAt;

    return f;
}

Folder *createRoot(void){
    return createFolder("", NULL);
}

Folder *mkdirFolder(Folder *parent, const char *name){
    if( !parent || !name || name[0] == '\0') return NULL;

    Folder *temp = parent->subFolder;
    while(temp){
        if(strcmp(temp->name, name) == 0){
            printf("mkdir: canno create directory, '%s' already exists\n", name);
            return NULL;
        }
        temp = temp->next;
    }

    Folder *newFolder = createFolder(name, parent);
    if(!newFolder){
        fprintf(stderr, "memory allocation failed for '%s'\n", name);
        return NULL;
    }

    newFolder->next = parent->subFolder;
    parent->subFolder = newFolder;

    parent->modifiedAt = time(NULL);
    return newFolder;
}

Folder *cd(Folder *current, const char *path){
    if(!current || !path)
        return current;

    Folder *dest = resolveFolderPath(current, path);
    if(!dest){
        printf("cd: no such directory found: %s\n", path);
        return current;
    }

    return dest;
}

void ls(const Folder *current){
    if(!current){
        printf("(no current directory)\n");
        return;
    }

    Folder *temp = current->subFolder;
    while(temp){
        printf("%s\t", temp->name);
        temp = temp->next;
    }
    printf("\n");
    
    File *file = current->files;
    while(file){
        printf("%s\t", file->name);
        file = file->next;
    }
    printf("\n");
}

static void printPathRecursive(const Folder *f){
    if(f == NULL) return;

    if(f->parent == NULL){
        printf("/");
        return;
    }

    printPathRecursive(f->parent);

    if(f->parent->parent == NULL){
        printf("%s", f->name);
    } else {
        printf("/%s", f->name);
    }
}

void printPWD(const Folder *current){
    if(!current){
        printf("(no current directory)\n");
        return;
    }

    if(current->parent == NULL){
        printf("/\n");
        return;
    }

    printPathRecursive(current);
    printf("\n");
}

void freeFolderRecursive(Folder *f){
    if(!f) return;

    Folder *child = f->subFolder;
    while(child){
        Folder *next = child->next;
        freeFolderRecursive(child);
        child = next;
    }

    File *file = f->files;
    while(file){
        File *next = file->next;
        free(file->content);
        free(file);
        file = next;
    }

    free(f);
}