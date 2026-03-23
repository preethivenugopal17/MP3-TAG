#include "MP3.h"

// Display names for frames
char *Frame[6] = {"Title", "Artist", "Album", "Year", "Genre", "Comment"};

void view_mp3(char *song)
{
    FILE *fp = fopen(song, "rb");
    if (fp == NULL)
    {
        perror("Error in opening the file");
        return;
    }

    /* Read ID3 header */
    char buffer[4];
    fread(buffer, 3, 1, fp);
    buffer[3] = '\0';

    if (strcmp(buffer, "ID3") != 0)
    {
        printf("Error: Not a valid MP3 file with ID3 tag.\n");
        fclose(fp);
        return;
    }

    printf("\n========================================\n");
    printf("\tMP3 Tag Information\n");
    printf("========================================\n\n");

    /* Skip version, flags, size (7 bytes) */
    fseek(fp, 7, SEEK_CUR);

    /* Process first 6 frames */
    for (int i = 0; i < 6; i++)
    {
        char tag[5] = {0};
        int size;
        char flags[2];

        /* Read frame ID */
        fread(tag, 4, 1, fp);
        fwrite(tag, 4, 1, stdout); // optional debug
        tag[4] = '\0';

        /* Read size */
        fread(&size, 4, 1, fp);
        size = convertBtoL(size);

        /* Read flags */
        fread(flags, 2, 1, fp);

        /* Skip encoding byte */
        fseek(fp, 1, SEEK_CUR);

        /* Read content */
        char *content = malloc(size);
        fread(content, size - 1, 1, fp);
        content[size - 1] = '\0';

        printf("%-10s : %s\n", Frame[i], content);
        free(content);
    }

    printf("\n========================================\n");
    fclose(fp);
}

/* Convert big-endian to little-endian */
int convertBtoL(int size)
{
    char *ptr = (char *)&size;
    for (int i = 0; i < 2; i++)
    {
        char temp = ptr[i];
        ptr[i] = ptr[3 - i];
        ptr[3 - i] = temp;
    }
    return size;
}
