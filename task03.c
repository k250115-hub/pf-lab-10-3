#include <stdio.h>
#include <string.h>

#define MAX 200
#define LEN 200

int words(char s[]) {
    int c = 0;
    char t[LEN];
    strcpy(t, s);
    char *p = strtok(t, " ");
    while(p) {
        c++;
        p = strtok(NULL, " ");
    }
    return c;
}

void load(char a[][LEN], int *n) {
    FILE *f = fopen("affirm.txt","r");
    *n = 0;
    if(!f) return;
    while(*n < MAX && fgets(a[*n], LEN, f)) {
        a[*n][strcspn(a[*n], "\n")] = 0;
        (*n)++;
    }
    fclose(f);
}

void save(char a[][LEN], int n) {
    FILE *f = fopen("affirm.txt","w");
    for(int i=0;i<n;i++) fprintf(f,"%s\n", a[i]);
    fclose(f);
}

int main() {
    char a[MAX][LEN];
    int n = 0;
    load(a, &n);

    while(1) {
        int op;
        printf("\n1 Add\n2 Search\n3 Update\n4 Delete\n-1 Exit\nChoice: ");
        scanf("%d",&op);
        getchar();

        if(op == -1) break;

        if(op == 1 && n < MAX) {
            char s[LEN];
            printf("Enter new: ");
            fgets(s, LEN, stdin);
            s[strcspn(s,"\n")] = 0;

            if(words(s) > 7) {
                printf("Too many words.\n");
                continue;
            }

            strcpy(a[n], s);
            n++;
        }

        else if(op == 2) {
            char s[LEN];
            printf("Search: ");
            fgets(s, LEN, stdin);
            s[strcspn(s,"\n")] = 0;

            for(int i=0;i<n;i++)
                if(strstr(a[i], s))
                    printf("%d: %s\n", i+1, a[i]);
        }

        else if(op == 3) {
            char old[LEN], nw[LEN];
            printf("Update which: ");
            fgets(old, LEN, stdin);
            old[strcspn(old,"\n")] = 0;

            for(int i=0;i<n;i++)
                if(strcmp(a[i], old) == 0) {
                    printf("New text: ");
                    fgets(nw, LEN, stdin);
                    nw[strcspn(nw,"\n")] = 0;

                    if(words(nw) > 7) {
                        printf("Too many words.\n");
                        break;
                    }

                    strcpy(a[i], nw);
                    break;
                }
        }

        else if(op == 4) {
            char s[LEN];
            printf("Delete: ");
            fgets(s, LEN, stdin);
            s[strcspn(s,"\n")] = 0;

            for(int i=0;i<n;i++)
                if(strcmp(a[i], s) == 0) {
                    for(int j=i;j<n-1;j++)
                        strcpy(a[j], a[j+1]);
                    n--;
                    break;
                }
        }
    }

    save(a, n);
    return 0;
}
