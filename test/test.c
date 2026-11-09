#include <dirent.h>
#include <stdio.h>
#include <windows.h>
#include <string.h>

int get_saves_names(const char *dir_path){
    const char *sample_ext = ".exe";
    const char *sample_name = "ucrt64";
    
    DIR *dir = opendir(dir_path);
    if (dir == NULL) {
        return 0;
    }

    struct dirent *entry;

    while ((entry = readdir(dir)) != NULL) {
        int is_name_right = 1;
        int dot_counter = 0;
        
        size_t len = strlen(entry->d_name);


        if (len < strlen(sample_name)) {
            is_name_right = 0;
        }
        else {
            // Проверяем имя
            for (int i = 0; i < strlen(sample_name); i++){
                if (sample_name[i] != entry->d_name[i]){
                    is_name_right = 0;
                }
            }
            // Проверяем расширение 
            for (int i = 0; i < strlen(sample_ext); i++){
                if (sample_ext[i] != entry->d_name[len - 4 + i]){
                    is_name_right = 0;
                }
            }
        }

        for (size_t i = 0; i < len; i++){
            if (entry->d_name[i] == '.'){
                dot_counter++;
            }
        }

        printf("file: %-15s | is valid: %d\n",  entry->d_name, is_name_right && (dot_counter == 1));}

    Sleep(10000);
    closedir(dir);
    return 1;
}

int main(){
    get_saves_names("C:/msys64");
    return 0;
}