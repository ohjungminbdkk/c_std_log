#include "logger.h"

#include <fcntl.h>
#include <unistd.h>
#include <time.h>
#include <stdio.h>
#include <string.h>

void write_log(const char *message) {
    int fd;
    time_t now;
    struct tm *t;
    char buffer[512];
    int len;

    now = time(NULL);
    t = localtime(&now);

    if (t == NULL){   
        return;
    }

    len = snprintf(
        buffer,
        sizeof(buffer),
        "%04d-%02d-%02d %02d:%02d:%02d : %s\n",
        t->tm_year + 1900,
        t->tm_mon + 1,
        t->tm_mday,
        t->tm_hour, 
        t->tm_min,
        t->tm_sec,
        message
    );

    if (len < 0) {
        return;
    }

    fd = open("app.log", O_CREAT | O_WRONLY | O_APPEND, 0644);
    if (fd == -1) {
        return;
    }

    write(fd, buffer, (size_t)len);
    close(fd);
}
