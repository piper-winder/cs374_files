// code  taken from previous assignment
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/types.h>

//helper functions to filter out files in dir
int startsWith(const char *str, const char *prefix) {
    return strncmp(str, prefix, strlen(prefix)) == 0;
}

int endsWith(const char *str, const char *suffix) {
    size_t strLen = strlen(str);
    size_t suffixLen = strlen(suffix);
    if (suffixLen > strLen) {
        return 0;
    }
    return strcmp(str + strLen - suffixLen, suffix) == 0;
}

char * findLargestFile(){
    
    //code to find the largest file
    DIR *dir;
    struct dirent *entry;
    struct stat fileStat;
    char *largestFile = NULL;
    off_t largestSize = -1;

    //check to make sure dir can be opened
    dir = opendir(".");
    if (dir == NULL) {
        perror("opendir");
        return NULL;
    }

    while ((entry = readdir(dir)) != NULL) {
        char *name = entry->d_name;

        //filter out entries
        if(startsWith(name, "movies_") && endsWith(name, ".csv"))
        {

            //get file stats
            stat(name, &fileStat);

            //compare to leading file
            if(fileStat.st_size > largestSize){
                largestSize = fileStat.st_size;
                //update largest file 
                if (largestFile != NULL) {
                    free(largestFile);
                }
                largestFile = malloc(strlen(name) + 1);
                strcpy(largestFile, name);
            }
        }
    }
    closedir(dir);
    printf("Largest file: %s\n", largestFile);
    return largestFile;
}

char * findSmallestFile(){
    //code to find the smallest file
    DIR *dir;
    struct dirent *entry;
    struct stat fileStat;
    char *smallestFile = NULL;
    off_t smallestSize = -1;

    //check to make sure dir can be opened
    dir = opendir(".");
    if (dir == NULL) {
        perror("opendir");
        return NULL;
    }

    while ((entry = readdir(dir)) != NULL) {
        char *name = entry->d_name;

        //filter out entries
        if(startsWith(name, "movies_") && endsWith(name, ".csv"))
        {

            //get file stats
            stat(name, &fileStat);

            //compare to leading file
            if(fileStat.st_size < smallestSize || smallestSize == -1){
                smallestSize = fileStat.st_size;
                //update smallest file 
                if (smallestFile != NULL) {
                    free(smallestFile);
                }
                smallestFile = malloc(strlen(name) + 1);
                strcpy(smallestFile, name);
            }
        }
    }
    closedir(dir);
    printf("Smallest file: %s\n", smallestFile);
    return smallestFile;
}

/*
* Function to offer the options for possible actions
*/
int offerOptions(){
    int option = 0;

    printf("1. Select file to process\n");
    printf("2. Exit the program\n\n");
    printf("Enter a choice 1 or 2: ");
    scanf("%d", &option);
    return option;
}

/*
* Function to offer the options for file process selection
* Returns the name of the file to process based on the user's selection
*/
char * selectFile(){
    int option = 0;

    printf("Enter 1 to pick the largest file\n");
    printf("Enter 2 to pick the smallest file\n");
    printf("Enter 3 to specify the name of a file\n\n");
    printf("Enter a choice from 1 to 3: ");
    scanf("%d", &option);
    printf("\n");
    
    if(option == 1){
        char *largestFile = findLargestFile();
        return largestFile;
    } else if (option == 2){
        char *smallestFile = findSmallestFile();
        return smallestFile;
    } else if (option == 3){
        char *fileName = malloc(100 * sizeof(char));
        printf("Enter the name of the file: ");
        scanf("%s", fileName);
        return fileName;
    } else {
        printf("Invalid option.\n");
        printf("\n");
        return selectFile();
    }
}

// Function to create a new directory
char * createDir(){
    char *dirName = malloc(100 * sizeof(char));
    int rand = random() % 10000;
    sprintf(dirName, "winderp.movies.%d", rand);
    mkdir(dirName, 0750);
    printf("Created directory with name %s\n", dirName);
    return dirName;
}

/*
* parses through movies, creates a file for each year, and writes the movie data to the corresponding file
*/
void processFile(char *filePath)
{
    printf("Now processing the chosen file names %s\n", filePath);
    
    // create directory
    char *dirName = createDir();

    // Open the specified file for reading only
    FILE *file = fopen(filePath, "r");

    char currLine[1024];
    int num = 0;

    //header line
    fgets(currLine, sizeof(currLine), file);
    // Read the file line by line
    while (fgets(currLine, sizeof(currLine), file))
    {
        //parse line to get title and year
        char *token = strtok(currLine, ",");
        char *title = token;
        token = strtok(NULL, ",");
        char *yearStr = token;
        int year = atoi(yearStr);
        
        //create/open file for year
        char path[1024];
        sprintf(path, "%s/%d.txt", dirName, year);
        FILE *yearFile = fopen(path, "a");
        chmod(path, 0640);

        //write title to file
        fprintf(yearFile, "%s\n", title);
        fclose(yearFile);
        num++;

    }
    fclose(file);
    //printf("Processed file %s and parsed data for %d movies\n", filePath, num);
}

//main function
int main(int argc, char *argv[])
{

    //options loop
    int option;
    do {
        option = offerOptions();
        switch (option){
            case 1: //offer options for file processing
                char *fileName = selectFile();
                printf("\n");
                //check if file exists
                if(access(fileName, F_OK) == -1){
                    printf("File does not exist. Try again.\n");
                    fileName = selectFile();
                }
                //process file                
                processFile(fileName);
                printf("file selected: %s\n", fileName);
                free(fileName);
                break;
            default:
                if(option != 2)
                {
                    printf("Invalid option.\n");
                    printf("\n");
                    option = offerOptions();
                }
        }
    } while (option != 2);

    /*free memory
    while(list != NULL)
    {
        struct movie *temp = list;
        list = list->next;
        while(temp->languages != NULL)
        {
            struct lingo *tempLingo = temp->languages;
            temp->languages = temp->languages->next;
            free(tempLingo->language);
            free(tempLingo);
        }
        while(temp->title != NULL)
        {
            free(temp->title);
            temp->title = NULL;
        }
        free(temp);
    }
    */
    return EXIT_SUCCESS;
}
