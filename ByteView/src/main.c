#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEFAULT_WIDTH 16U
#define MAX_WIDTH 32U

static void print_usage(const char *program) {
    fprintf(stderr, "Usage: %s [--width 1..32] <file>\n", program);
}

static int parse_width(const char *text, size_t *width) {
    char *end = NULL;
    errno = 0;
    unsigned long value = strtoul(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0' || value < 1UL || value > MAX_WIDTH) {
        return 0;
    }
    *width = (size_t)value;
    return 1;
}

static int dump_file(FILE *file, size_t width) {
    unsigned char buffer[MAX_WIDTH];
    uint64_t offset = 0;

    for (;;) {
        size_t count = fread(buffer, 1U, width, file);
        if (count == 0U) {
            if (ferror(file)) {
                perror("byteview: read error");
                return 1;
            }
            break;
        }

        printf("%08" PRIx64 "  ", offset);
        for (size_t i = 0U; i < width; ++i) {
            if (i < count) {
                printf("%02x ", (unsigned int)buffer[i]);
            } else {
                fputs("   ", stdout);
            }
        }

        fputs(" |", stdout);
        for (size_t i = 0U; i < count; ++i) {
            unsigned char byte = buffer[i];
            putchar(isprint((int)byte) ? (int)byte : '.');
        }
        for (size_t i = count; i < width; ++i) {
            putchar(' ');
        }
        puts("|");

        offset += (uint64_t)count;
    }

    return 0;
}

int main(int argc, char **argv) {
    size_t width = DEFAULT_WIDTH;
    const char *filename = NULL;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            print_usage(argv[0]);
            return 0;
        }
        if (strcmp(argv[i], "--width") == 0) {
            if (i + 1 >= argc || !parse_width(argv[i + 1], &width)) {
                fputs("byteview: width must be an integer from 1 to 32\n", stderr);
                print_usage(argv[0]);
                return 2;
            }
            ++i;
        } else if (filename == NULL) {
            filename = argv[i];
        } else {
            print_usage(argv[0]);
            return 2;
        }
    }

    if (filename == NULL) {
        print_usage(argv[0]);
        return 2;
    }

    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        fprintf(stderr, "byteview: cannot open '%s': %s\n", filename, strerror(errno));
        return 1;
    }

    int result = dump_file(file, width);
    if (fclose(file) != 0) {
        perror("byteview: close error");
        return 1;
    }
    return result;
}
