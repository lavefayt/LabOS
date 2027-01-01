#define _POSIX_C_SOURCE 200809L
#include "process.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Keep checks active even when compiled with -DNDEBUG.
#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "%s:%d: check failed: %s\n", __FILE__, __LINE__, #condition); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

static char path[] = "/tmp/labos-input-XXXXXX";

static void write_input(const char *data, size_t size)
{
    FILE *file = fopen(path, "wb");
    CHECK(file);
    CHECK(fwrite(data, 1, size, file) == size);
    CHECK(fclose(file) == 0);
}

static void expect_error(void)
{
    PCB sentinel;
    PCB *rows = &sentinel;
    size_t count = 1;
    int result = read_processes(path, &rows, &count);
    CHECK(result == -1);
    CHECK(!rows && count == 0);
}

static void check_reset(const PCB *p)
{
    CHECK(p->pid == 9 && p->arrival_time == 4);
    CHECK(p->burst_time == 7 && p->priority == -3);
    CHECK(p->remaining_time == 7 && p->completion_time == -1);
    CHECK(p->waiting_time == 0 && p->turnaround_time == 0);
}

int main(void)
{
    int fd = mkstemp(path);
    CHECK(fd >= 0 && close(fd) == 0);
    const char valid[] = " 9\t4 7 -3\r\n1 0 2147483636 -2147483648";
    write_input(valid, sizeof valid - 1);
    PCB *rows;
    size_t count;
    int result = read_processes(path, &rows, &count);
    CHECK(result == 0 && count == 2);
    check_reset(&rows[0]);
    CHECK(rows[1].pid == 1 && rows[1].priority == INT_MIN);
    rows[0].completion_time = 14;
    rows[0].remaining_time = 0;
    rows[0].waiting_time = 3;
    rows[0].turnaround_time = 10;
    rows[1].remaining_time = 0;
    reset_processes(rows, count);
    check_reset(&rows[0]);
    CHECK(rows[1].remaining_time == rows[1].burst_time);
    free(rows);

    FILE *file = fopen(path, "w");
    CHECK(file);
    for (int i = 1; i <= 100; ++i)
        CHECK(fprintf(file, "%d 0 1 0\n", i) > 0);
    CHECK(fclose(file) == 0);
    result = read_processes(path, &rows, &count);
    CHECK(result == 0 && count == 100);
    for (size_t i = 0; i < count; ++i)
        CHECK(rows[i].pid == (int)i + 1);
    free(rows);

    const char *bad[] = {
        "", "\n", "1 0 1", "1 0 1 2 3", "1 0 1 x", "1 0 1 2x",
        "1+0 1 2", "1 0 1 2\n1 1 2 3", "0 0 1 2", "1 -1 1 2",
        "1 0 0 2", "1 0 -1 2", "2147483648 0 1 2", "1 0 1 -2147483649",
        "1 0 9999999999999999999999 2", "1 0 1 0\n2 2147483646 1 0"
    };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; ++i) {
        write_input(bad[i], strlen(bad[i]));
        expect_error();
    }
    const char binary[] = "1 0 1 2\0junk";
    write_input(binary, sizeof binary - 1);
    expect_error();
    CHECK(remove(path) == 0);
    expect_error();
    puts("Parser and reset checks passed");
}
