#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

 void help ()
{

    printf("Usage: cpCopy <filename> <filename>\n");

};

 void copyFile (int fd1, int fd2)
{

    size_t s;
    char buff[100];

    while ((s = read(fd1, buff, sizeof(buff))) != 0)
    {

        write(fd2, buff, s);

    }

};

 int main (int argc, char * argv[])
{

    if (argc != 3)
    {

        help();

        return 1;

    }

    int fd1 = open(argv[1], O_RDONLY);

    if (fd1 == -1)
    {

        printf("Invalid filename: %s\n", argv[1]);

        return 1;

    }

    int fd2 = open(argv[2], O_CREAT | O_WRONLY | O_TRUNC, S_IRUSR | S_IWUSR);

    if (fd2 == -1)
    {

        printf("Invalid filename: %s\n", argv[2]);

        return 1;

    }


    copyFile(fd1, fd2);


    close(fd1);

    close(fd2);

    return 0;

};
