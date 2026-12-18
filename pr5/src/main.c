#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

extern long find_sig(const uint8_t *buf, long len,
                     const uint8_t *sig, long siglen);
extern long count_sig(const uint8_t *buf, long len,
                      const uint8_t *sig, long siglen);
extern long scan_file(const char *path, const uint8_t *sig, long siglen);
extern long scan_file_count(const char *path, const uint8_t *sig, long siglen);
extern long scan_dir(const char *dir, const uint8_t *sig, long siglen);

static const uint8_t SIGNATURE[] = {
    0xCA, 0xFE, 0xBA, 0xBE, 0x00, 0x01
};

void report_result(const char *path, long result) {
    if (result >= 0) {
        printf("[DETECTED] %s (offset 0x%lx)\n", path, result);
    } else if (result == -1) {
        printf("[clean]    %s\n", path);
    } else {
        printf("[error]    %s\n", path);
    }
}

static int scan_one_with_count(const char *path) {
    long result = scan_file_count(
        path, SIGNATURE, (long)sizeof(SIGNATURE));
    if (result >= 0) {
        printf("[COUNT]    %s (%ld occurrence%s)\n",
               path, result, result == 1 ? "" : "s");
        return 0;
    }
    printf("[error]    %s\n", path);
    return 1;
}

int main(int argc, char **argv) {
    int count_mode = 0;
    const char *path = NULL;

    if (argc == 2) {
        path = argv[1];
    } else if (argc == 3 && strcmp(argv[1], "--count") == 0) {
        count_mode = 1;
        path = argv[2];
    } else {
        fprintf(stderr, "Usage: %s [--count] <file|directory>\n", argv[0]);
        return 1;
    }

    struct stat status;
    if (stat(path, &status) != 0) {
        perror("stat");
        return 1;
    }

    const long siglen = (long)sizeof(SIGNATURE);
    if (count_mode) {
        if (S_ISDIR(status.st_mode)) {
            fprintf(stderr, "--count accepts a regular file\n");
            return 1;
        }
        return scan_one_with_count(path);
    }

    if (S_ISDIR(status.st_mode)) {
        const long infected = scan_dir(path, SIGNATURE, siglen);
        if (infected < 0) {
            fprintf(stderr, "Cannot scan directory\n");
            return 1;
        }
        printf("Infected files: %ld\n", infected);
        return 0;
    }

    report_result(path, scan_file(path, SIGNATURE, siglen));
    return 0;
}
