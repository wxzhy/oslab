// 打印包含指定字符串的行
// 不要求实现正则匹配
// 要求实现 -r 的功能
// 使用 fgets 逐行读取
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <dirent.h>

void grep_in_file(const char *filename, const char *search_str, int is_multifile) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror(filename);
        return;
    }
    
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, search_str)) {
            if (is_multifile) {
                printf("%s:%s", filename, line);
            } else {
                printf("%s", line);
            }
        }
    }
    fclose(file);
}

// 递归遍历目录
void grep_in_directory(const char *dir_path, const char *search_str, int is_multifile) {
    DIR *dir = opendir(dir_path);
    if (!dir) {
        perror(dir_path);
        return;
    }

    struct dirent *entry;
    char path[4096];
    while ((entry = readdir(dir)) != NULL) {
        // 跳过 . 和 ..
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        snprintf(path, sizeof(path), "%s/%s", dir_path, entry->d_name);

        if (entry->d_type == DT_DIR) {
            grep_in_directory(path, search_str, is_multifile);
        } else if (entry->d_type == DT_REG) {
            grep_in_file(path, search_str, is_multifile);
        }
    }

    closedir(dir);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s [-r] <search_string> <path>\n", argv[0]);
        return EXIT_FAILURE;
    }
    int is_multifile = 0;
    const char *search_str = NULL;
    const char *path = NULL;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-r") == 0) {
            is_multifile = 1;
        } else if (search_str == NULL) {
            search_str = argv[i];
        } else if (path == NULL) {
            path = argv[i];
        }
    }

    if (!search_str) {
        fprintf(stderr, "Missing search string.\n");
        return EXIT_FAILURE;
    }
    if (!path) {
        path = "."; // 默认当前目录
    }

    struct stat st;
    if (is_multifile) {
        if (stat(path, &st) == 0 && S_ISDIR(st.st_mode)) {
            grep_in_directory(path, search_str, is_multifile);
        } else if (stat(path, &st) == 0 && S_ISREG(st.st_mode)) {
            grep_in_file(path, search_str, is_multifile);
        } else {
            fprintf(stderr, "Invalid path: %s\n", path);
            return EXIT_FAILURE;
        }
    } else {
        grep_in_file(path, search_str, is_multifile);
    }

    return EXIT_SUCCESS;
}