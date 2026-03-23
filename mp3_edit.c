#include "MP3.h"

void edit_mp3(char *filename, char *tag, char *newname)
{
    char edittags[5];

    /* Map option to ID3 frame */
    if (strcmp(tag, "-t") == 0) strcpy(edittags, "TIT2");      // Title
    else if (strcmp(tag, "-a") == 0) strcpy(edittags, "TPE1"); // Artist
    else if (strcmp(tag, "-A") == 0) strcpy(edittags, "TALB"); // Album
    else if (strcmp(tag, "-y") == 0) strcpy(edittags, "TYER"); // Year
    else if (strcmp(tag, "-m") == 0) strcpy(edittags, "TCON"); // Genre
    else if (strcmp(tag, "-c") == 0) strcpy(edittags, "COMM"); // Comment
    else
    {
        printf("Invalid edit option\n");
        return;
    }

    FILE *fp = fopen(filename, "rb");
    if (!fp)
    {
        perror("Error opening MP3 file");
        return;
    }

    FILE *tmp = fopen("duplicate.mp3", "wb");
    if (!tmp)
    {
        perror("Error creating temporary file");
        fclose(fp);
        return;
    }

    /* Copy 10-byte ID3 header */
    char header[10];
    fread(header, 10, 1, fp);
    fwrite(header, 10, 1, tmp);

    /* Process first 6 frames */
    for (int i = 0; i < 6; i++)
    {
        char frame_id[5] = {0};
        int size;
        char flags[2];

        fread(frame_id, 4, 1, fp);
        fwrite(frame_id, 4, 1, tmp);

        fread(&size, 4, 1, fp);
        fread(flags, 2, 1, fp);

        int actual_size = convertBtoL(size);

        if (strcmp(frame_id, edittags) == 0)
        {
            /* New frame size = encoding byte + text */
            int new_size = strlen(newname) + 1;
            int be_size = convertBtoL(new_size);

            fwrite(&be_size, 4, 1, tmp);
            fwrite(flags, 2, 1, tmp);

            char encoding = 0x00;
            fwrite(&encoding, 1, 1, tmp);
            fwrite(newname, strlen(newname), 1, tmp);

            /* Skip old frame data */
            fseek(fp, actual_size, SEEK_CUR);
            break;
        }
        else
        {
            fwrite(&size, 4, 1, tmp);
            fwrite(flags, 2, 1, tmp);

            char *data = malloc(actual_size);
            fread(data, actual_size, 1, fp);
            fwrite(data, actual_size, 1, tmp);
            free(data);
        }
    }

    /* FAST copy of remaining MP3 data */
    char buffer[4096];
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), fp)) > 0)
    {
        fwrite(buffer, 1, bytes, tmp);
    }

    fclose(fp);
    fclose(tmp);

    remove(filename);
    rename("duplicate.mp3", filename);

    printf("MP3 tag edited successfully ✅\n");
}
