#include "src/game.c"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

/* Helper to write a quoted string field (handles commas and quotes) */
static void fput_quoted(FILE* fp, const char* str) {
    if (!str) {
        fputs("\"\"", fp);
        return;
    }
    fputc('"', fp);
    while (*str) {
        if (*str == '"') {
            fputc('"', fp);  /* escape quote by doubling */
        }
        fputc(*str, fp);
        str++;
    }
    fputc('"', fp);
}

/* Write an array of creatures to CSV */
int write_creatures_to_csv(const char* filename, struct creatureS* creatures, size_t count) {
    if (!filename || !creatures) {
        return -1;
    }

    FILE* fp = fopen(filename, "w");
    if (!fp) {
        perror("Failed to open CSV file");
        return -1;
    }

    /* Write CSV header */
    fprintf(fp, "name,cmove,spells,cdefense,mexp,sleep,aaf,ac,speed,cchar,hd1,hd2,attack1,attack2,attack3,attack4,level\n");

    /* Write each creature */
    for (size_t i = 0; i < count; i++) {
        struct creatureS* c = &creatures[i];

        fput_quoted(fp, c->name);
        fprintf(fp, ",%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u\n",
                c->cmove,
                c->spells,
                (unsigned int)c->cdefense,
                (unsigned int)c->mexp,
                (unsigned int)c->sleep,
                (unsigned int)c->aaf,
                (unsigned int)c->ac,
                (unsigned int)c->speed,
                (unsigned int)c->cchar,
                (unsigned int)c->hd[0],
                (unsigned int)c->hd[1],
                (unsigned int)c->attack_list[0],
                (unsigned int)c->attack_list[1],
                (unsigned int)c->attack_list[2],
                (unsigned int)c->attack_list[3],
                (unsigned int)c->level);
    }

    fclose(fp);
    return 0;
}

/* Example usage / test program */
int main(void) {
    int result = write_creatures_to_csv("creatures.csv", AP(creatureD));
    if (result == 0) {
        printf("CSV file 'creatures.csv' generated successfully!\n");
    }
    return result;
}
