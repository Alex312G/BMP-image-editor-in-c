#include "bmp_io_rgb.h"
#include <math.h>
#include <string.h>
/// de rezolvat facut functie pt tag sa nu mai am atatea copieri
/// IMAGE STRUCT
struct image_struct{
    int N, M;
    unsigned char ***img;
};
struct imag_name{
    char *name;
    struct image_struct imag;
}imagine[1001];///pot aloca dinamic in fct de cate citesc, pe alta data
int nr = 0; /// number of images right now

unsigned char ***crop(unsigned char ***img, int x1, int y1, int x2, int y2,int tag){
    unsigned char ***img_n;
    int N0 = imagine[tag].imag.N, M0 = imagine[tag].imag.M;
    int N = x2-x1, M = y2-y1;
    img_n = malloc(N*sizeof(*img_n));
    if(img_n == NULL)
    {
        fprintf(stderr, "malloc esuat");
        exit(-1);
    }
    for(int i = 0; i<N; i++)
    {
        img_n[i] = malloc(M*sizeof(**img_n));
        if(img_n[i] == NULL)
        {
            for(int j = 0; j<=i; j++)
                free(img_n[j]);
            free(img_n);
            fprintf(stderr, "malloc esuat");
            exit(-1);
        }
    }
    for(int i = 0; i<N; i++)
    {
        for(int j = 0; j<M; j++)
        {
            img_n[i][j] = malloc(3);
            
            if(img_n[i][j] == NULL)
            {
                for(int k = 0; k<=i; k++)
                {
                    for(int l = 0; l<M; l++)
                    {
                        free(img_n[k][l]);
                    }
                    free(img_n[k]);
                }
                free(img_n);
                fprintf(stderr, "malloc esuat");
                exit(-1);
            }
            img_n[i][j][0] = img_n[i][j][1] = img_n[i][j][2] = 255;
        }
    }
    int p1 = 0, p2 = 0;
    for(int i = x1; i<x2; i++)
    {
        for(int j = y1; j<y2; j++)
        {
            img_n[p2][p1][0] = img[i][j][0];
            img_n[p2][p1][1] = img[i][j][1];
            img_n[p2][p1][2] = img[i][j][2]; 
            p1++;
        }
        p1 = 0;
        p2++;
    }
    
    for(int i = 0; i<N0; i++)
    {
       for(int j = 0; j<M0; j++)
        {
            free(img[i][j]);
        }
        free(img[i]);
    }
    free(img);
    if(x1 <= x2 && y1 <= y2)
    {
        imagine[tag].imag.N = x2-x1;
        imagine[tag].imag.M = y2-y1;
    }
    return img_n;
    
}
// void crop(unsigned char ***img, int x1, int y1, int x2, int y2,int tag)
// {
//     ///Optiune 1 crop fac toata imaginea alba in afara triunghiului, optiunea 2 caut un mod de a da crop altcumva
//     int p1 = 0, p2 = 0;
//     for(int i = x1; i<x2; i++)
//     {
//         for(int j = y1; j<y2; j++)
//         {
//             img[p2][p1][0] = img[i][j][0];
//             img[p2][p1][1] = img[i][j][1];
//             img[p2][p1][2] = img[i][j][2]; 
//             p1++;
//         }
//         p1 = 0;
//         p2++;
//     }
//     if(x1 <= x2 && y1 <= y2)
//     {
//         imagine[tag].imag.N = x2-x1;
//         imagine[tag].imag.M = y2-y1;
//     }
// }

void alb_negru(unsigned char ***img, int N, int M)
{
    for(int i = 0; i<N; i++)
    {
        for(int j = 0; j<M; j++)
        {
            int val = (img[i][j][0] + img[i][j][1] + img[i][j][2]) / 3;
            img[i][j][0] = val;
            img[i][j][1] = val;
            img[i][j][2] = val;
        }
    }
}
unsigned char ***make_square(unsigned char ***img, int N, int M)
{
    unsigned char ***img_n;
    int S = N > M ? N : M;
    int displacedN = (S-N) / 2, displacedM = (S-M) / 2;
    img_n = malloc(S*sizeof(*img_n));
    if(img_n == NULL)
    {
        fprintf(stderr, "Malloc a esuat");
        exit(-1);
    }
    for(int i = 0; i<S; i++)
    {
        img_n[i] = malloc(S*sizeof(**img_n));
        if(img_n[i] == NULL)
        {
            for(int j = 0; j<i; j++)
                free(img_n[j]);
            free(img_n);
            fprintf(stderr, "malloc esuat");
            exit(-1);
        }
    }
    for(int i = 0; i<S; i++)
    {
        for(int j = 0; j<S; j++)
        {
            img_n[i][j] = malloc(3);
            if(img_n[i][j] == NULL)
            {
                for(int k = 0; k<i; k++)
                {
                    for(int l = 0; l<S; l++)
                    {
                        free(img_n[k][l]);
                    }
                    free(img_n[k]);
                }
                for(int l = 0; l<j; l++)
                    free(img_n[i][l]);
                for(int k = i; k<S; k++)
                    free(img_n[k]);
                free(img_n);
                fprintf(stderr, "malloc esuat");
                exit(-1);
            }
            img_n[i][j][0] = img_n[i][j][1] = img_n[i][j][2] = 255;
        }
    }
    for(int i = 0; i<N; i++)
    {
        for(int j = 0; j<M; j++)
        {
            img_n[i+displacedN][j+displacedM][0] = img[i][j][0];
            img_n[i+displacedN][j+displacedM][1] = img[i][j][1];
            img_n[i+displacedN][j+displacedM][2] = img[i][j][2];
        }
    }
    for(int i = 0; i<N; i++)
    {
       for(int j = 0; j<M; j++)
        {
            free(img[i][j]);
        }
        free(img[i]);
    }
    free(img);
    return img_n;
}
float numf[] = {0,9,16,1,1,1}, filter[6][9] = {0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,2,1,2,4,2,1,2,1,0,-1,0,-1,5,-1,0,-1,0,0,1,0,1,-4,1,0,1,0,-2,-1,0,-1,1,1,0,1,2};
unsigned char ***filter_AI(unsigned char ***img, int type, int N, int M)
{
    unsigned char ***img_n;
    //int displaced = (M-N) / 2, imagv = displaced + N;
    img_n = malloc(N*sizeof(*img_n));
    if(img_n == NULL)
    {
        fprintf(stderr, "malloc esuat");
        exit(-1);
    }
    for(int i = 0; i<N; i++)
    {
        img_n[i] = malloc(M*sizeof(**img_n));
        if(img_n[i] == NULL)
        {
            for(int j = 0; j<=i; j++)
                free(img_n[j]);
            free(img_n);
            fprintf(stderr, "malloc esuat");
            exit(-1);
        }
    }
    for(int i = 0; i<N; i++)
    {
        for(int j = 0; j<M; j++)
        {
            img_n[i][j] = malloc(3);
            if(img_n[i][j] == NULL)
            {
                for(int k = 0; k<i; k++)
                {
                    for(int l = 0; l<M; l++)
                    {
                        free(img_n[k][l]);
                    }
                    free(img_n[k]);
                }
                free(img_n);
                fprintf(stderr, "malloc esuat");
                exit(-1);
            }
            img_n[i][j][0] = img[i][j][0];
            img_n[i][j][1] = img[i][j][1];
            img_n[i][j][2] = img[i][j][2];
        }
    }
    for(int i = 2; i<N-2; i++)
    {
        for(int j = 2; j<M-2; j++)
        {
            float val1 = 0, val2 = 0, val3 = 0;
            for(int k = 1; k<=9; k++)
            {
                val1 += filter[type][k-1]/numf[type] * img[i + (k-1)/3-1][j + (k-1)%3-1][0];
                val2 += filter[type][k-1]/numf[type] * img[i + (k-1)/3-1][j + (k-1)%3-1][1];
                val3 += filter[type][k-1]/numf[type] * img[i + (k-1)/3-1][j + (k-1)%3-1][2];
            }
            val1 = round(val1);
            val2 = round(val2);
            val3 = round(val3);
            val1 = (int)val1;
            val2 = (int)val2;
            val3 = (int)val3;
            if(val1 > 255) val1 = 255;
                else
               if(val1 < 0) val1 = 0;
            if(val2 > 255) val2 = 255;
                else
                 if(val2 < 0) val2 = 0;
            if(val3 > 255) val3 = 255;
                else
              if(val3 < 0) val3 = 0;
            val1 = (unsigned char)val1;
            img_n[i][j][0] = val1;
            val2 = (unsigned char)val2;
            img_n[i][j][1] = val2;
            val3 = (unsigned char)val3;
            img_n[i][j][2] = val3;
        }
    }
    for(int i = 0; i<N; i++)
    {
       for(int j = 0; j<M; j++)
        {
            free(img[i][j]);
        }
        free(img[i]);
    }
    free(img);
    return img_n;
}
void dreptunghi(unsigned char ***img, int x1, int y1, int x2, int y2, int r, int g, int b)
{
    for(int i = x1; i <= x2; i++)
    {
        img[i][y1][0] = r;
        img[i][y1][1] = g;
        img[i][y1][2] = b;
        img[i][y2][0] = r;
        img[i][y2][1] = g;
        img[i][y2][2] = b;
        
    }
    for(int i = y1; i <= y2; i++)
    {
        img[x1][i][0]= r;
        img[x1][i][1]= g;
        img[x1][i][2]= b;
        img[x2][i][0]= r;
        img[x2][i][1]= g;
        img[x2][i][2]= b;
    
    }
}
void paste_image(unsigned char ***base_img, int N_base, int M_base, unsigned char ***paste_img, int N_paste, int M_paste, int x, int y)
{
    for(int i = x; i<N_base && i-x < N_paste; i++)
    {
        for(int j = y; j<M_base && j-y < M_paste; j++)
        {
            base_img[i][j][0] = paste_img[i-x][j-y][0];
            base_img[i][j][1] = paste_img[i-x][j-y][1];
            base_img[i][j][2] = paste_img[i-x][j-y][2];
        }
    }
    //bmp_write("output.bmp", base_img, N, M);
}
unsigned char ***create_img(int N, int M)
{
    unsigned char ***img_n;
    img_n = malloc(N*sizeof(*img_n));
    if(img_n == NULL)
    {
        fprintf(stderr, "malloc esuat");
        exit(-1);
    }
    for(int i = 0; i<N; i++)
    {
        img_n[i] = malloc(M*sizeof(**img_n));
        if(img_n[i] == NULL)
        {
            for(int j = 0; j<=i; j++)
                free(img_n[j]);
            free(img_n);
            fprintf(stderr, "malloc esuat");
            exit(-1);
        }
    }
    for(int i = 0; i<N; i++)
    {
        for(int j = 0; j<M; j++)
        {
            img_n[i][j] = malloc(3);
            
            if(img_n[i][j] == NULL)
            {
                for(int k = 0; k<=i; k++)
                {
                    for(int l = 0; l<M; l++)
                    {
                        free(img_n[k][l]);
                    }
                    free(img_n[k]);
                }
                free(img_n);
                fprintf(stderr, "malloc esuat");
                exit(-1);
            }
            img_n[i][j][0] = img_n[i][j][1] = img_n[i][j][2] = 255;
        }
    }
    return img_n;
    /*for(int i = 0; i<M; i++)
    {
        for(int j = 0; j<M; j++)
        {
            free(img_n[i][j]);
        }
        free(img_n[i]);
    }
    free(img_n);*/
}
void free_allimg(int nr)
{
    for(int numimg = 0; numimg < nr; numimg++)
    {
        free(imagine[numimg].name);
        int n = imagine[numimg].imag.N;
        int m = imagine[numimg].imag.M;
        for(int i = 0; i<n; i++)
        {
            for(int j = 0; j<m; j++)
            {
                free(imagine[numimg].imag.img[i][j]);
            }
            free(imagine[numimg].imag.img[i]);
        }
        free(imagine[numimg].imag.img);
    }
}
void image_clear(unsigned char ***img, int n, int m, int r, int g, int b)
{
    for(int i = 0; i < n; i ++)
    {
        for(int j = 0; j < m; j ++)
        {
            img[i][j][0] = r;
            img[i][j][1] = g;
            img[i][j][2] = b;
        }
    }
}
int main(void)
{
    //= bmp_read("alpaca.bmp", &N, &M);
    FILE *f = fopen("comenzi.txt", "r");
    if(f == NULL)
    {
        fprintf(stderr, "Nu am putut accesa fisierul");
        return -1;
    }
    char *s = malloc(50 * sizeof(char));
    char *lastg = fgets(s,50,f);
    while(lastg){
        char *p = strtok(s, " \n");
        if(strcmp(p, "LOAD") == 0)
        {
            p = strtok(NULL, " \n");
            char *cv = malloc((strlen(p)+1) * sizeof(char));
            if(cv == NULL)
            {
                fprintf(stderr, "Eroare de alocare a memoriei");
                exit(-1);
            }
            strcpy(cv, p);
            imagine[nr].name = cv;
            p=strtok(NULL, " \n");
            unsigned char ***imag = bmp_read(p, &imagine[nr].imag.N, &imagine[nr].imag.M);
            imagine[nr].imag.img = imag; 
            nr++;
        }
        else
        if(strcmp(p, "CREATE") == 0)    
        {
            //printf("1");
            p = strtok(NULL, " \n");
            char *end, *cv = malloc((strlen(p)+1) * sizeof(char));
            if(cv == NULL)
            {
                fprintf(stderr, "Eroare de alocare a memoriei");
                exit(-1);
            }
            strcpy(cv, p);
            imagine[nr].name = cv;
            p = strtok(NULL, " \n");
            int n = strtol(p,&end,10);
            p = strtok(NULL, " \n");
            int m = strtol(p,&end,10);
            imagine[nr].imag.N = n;
            imagine[nr].imag.M = m; 
            imagine[nr].imag.img = create_img(n, m);
           ///bmp_write("cv.bmp", imagine[nr].imag.img, n, m);
            nr++;
        }
        else
        if(strcmp(p, "CLEAR") == 0)
        {
            p = strtok(NULL, " \n");
            int tag = -1;
            char *end;
            for(int i = 0; i < nr; i++)
            {
                if(strcmp(p, imagine[i].name) == 0)
                {
                    tag = i;
                    break;
                }
            }
            if(tag == -1)
            {
                ///error handle no such image
                free_allimg(nr);
                fprintf(stderr, "ERROR: IMAGE NOT FOUND, Clear");
                exit(-1);
            }
            p = strtok(NULL, " \n");
            int r = strtol(p,&end,10);
            p = strtok(NULL, " \n");
            int g = strtol(p,&end,10);
            p = strtok(NULL, " \n");
            int b = strtol(p,&end,10);
            image_clear(imagine[tag].imag.img,imagine[tag].imag.N,imagine[tag].imag.M,r,g,b);
        }
        else
        if(strcmp(p, "RECTANGLE") == 0)
        {
            p = strtok(NULL, " \n");
            int tag = -1;
            char *end;
            for(int i = 0; i < nr; i++)
            {
                if(strcmp(p, imagine[i].name) == 0)
                {
                    tag = i;
                    break;
                }
            }
            if(tag == -1)
            {
                ///error handle no such image
                free_allimg(nr);
                fprintf(stderr, "ERROR: IMAGE NOT FOUND, Rectangle");
                exit(-1);
            }
            p = strtok(NULL, " \n");
            int x1 = strtol(p,&end,10);
            p = strtok(NULL, " \n");
            int y1 = strtol(p,&end,10);
            p = strtok(NULL, " \n");
            int x2 = strtol(p,&end,10);
            p = strtok(NULL, " \n");
            int y2 = strtol(p,&end,10);
            p = strtok(NULL, " \n");
            int r = strtol(p,&end,10);
            p = strtok(NULL, " \n");
            int g = strtol(p,&end,10);
            p = strtok(NULL, " \n");
            int b = strtol(p,&end,10);
            int n = imagine[tag].imag.N, m = imagine[tag].imag.M;
            if(0<=x1 && x1<n && y1>=0 && y1<m && y2>=0 && x2>=0 && x2<n && y2<m)
                dreptunghi(imagine[tag].imag.img,x1,y1,x2,y2,r,g,b);
            else
            {
                fprintf(stderr, "Ai iesit din imagine");
                free_allimg(nr);
                exit(-1);
            }
        }
        else
        if(strcmp(p, "PASTE") == 0)
        {
            p = strtok(NULL, " \n");
            int tag1 = -1, tag2 = -1;
            char *cv = malloc(30 * sizeof(char)), *end;
            if(cv == NULL)
            {
                fprintf(stderr, "Eroare de alocare a memoriei");
                exit(-1);
            }
            strcpy(cv,p);
            p = strtok(NULL, " \n");
            for(int i = 0; i < nr && (tag1 == -1 || tag2 == -1); i++)
            {
                if(strcmp(cv, imagine[i].name) == 0)
                {
                    tag1 = i;
                }
                if(strcmp(p, imagine[i].name) == 0)
                {
                    tag2 = i;
                }
            }
            free(cv);
            if(tag1 == -1 || tag2 == -1 || tag1 == tag2)
            {
                free_allimg(nr);
                fprintf(stderr, "ERROR: IMAGE NOT FOUND, Paste");
                exit(-1);
            }
            p = strtok(NULL, " \n");
            int x = strtol(p,&end,10);
            p = strtok(NULL, " \n");
            int y = strtol(p,&end,10);
            if(x >= 0 && y >= 0)
                paste_image(imagine[tag1].imag.img,imagine[tag1].imag.N,imagine[tag1].imag.M,imagine[tag2].imag.img,imagine[tag2].imag.N,imagine[tag2].imag.M,x,y);
            else
            {
                free_allimg(nr);
                fprintf(stderr, "Coordonate din afara intervalului");
                exit(-1);
            }
        }
        else
        if(strcmp(p, "SAVE") == 0)
        {
            p = strtok(NULL, " \n");
            int tag = -1;
            for(int i = 0; i < nr; i++)
            {
                if(strcmp(p, imagine[i].name) == 0)
                {
                    tag = i;
                    break;
                }
            }
            if(tag == -1)
            {
                ///error handle no such image
                free_allimg(nr);
                fprintf(stderr, "ERROR: IMAGE NOT FOUND, Save");
                exit(-1);
            }
            p = strtok(NULL, " \n");
            bmp_write(p, imagine[tag].imag.img, imagine[tag].imag.N, imagine[tag].imag.M);
        }
        else
        if(strcmp(p, "CROP") == 0)
        {
            p = strtok(NULL, " \n");
            int tag = -1;
            char *end;
            for(int i = 0; i < nr; i++)
            {
                if(strcmp(p, imagine[i].name) == 0)
                {
                    tag = i;
                    break;
                }
            }
            if(tag == -1)
            {
                ///error handle no such image
                free_allimg(nr);
                fprintf(stderr, "ERROR: IMAGE NOT FOUND, Crop");
                exit(-1);
            }
            p = strtok(NULL, " \n");
            int x1 = strtol(p,&end,10);
            p = strtok(NULL, " \n");
            int y1 = strtol(p,&end,10);
            p = strtok(NULL, " \n");
            int x2 = strtol(p,&end,10);
            p = strtok(NULL, " \n");
            int y2 = strtol(p,&end,10);
            int n = imagine[tag].imag.N, m = imagine[tag].imag.M;
            if(0<=x1 && x1<x2 && x2<=n && 0<=y1 && y1<y2 && y2<=m)
                imagine[tag].imag.img = crop(imagine[tag].imag.img,x1,y1,x2,y2,tag);
            else
            {
                fprintf(stderr, "Ai iesit din imagine");
                free_allimg(nr);
                exit(-1);
            }
        }
        else
        if(strcmp(p, "GRAYSCALE") == 0)
        {
            p = strtok(NULL, " \n");
            int tag = -1;
            for(int i = 0; i < nr; i++)
            {
                if(strcmp(p, imagine[i].name) == 0)
                {
                    tag = i;
                    break;
                }
            }
            if(tag == -1)
            {
                ///error handle no such image
                free_allimg(nr);
                fprintf(stderr, "ERROR: IMAGE NOT FOUND, Grayscale");
                exit(-1);
            }
            alb_negru(imagine[tag].imag.img, imagine[tag].imag.N, imagine[tag].imag.M);
        }
        else
        if(strcmp(p,"SQUARE") == 0)
        {
            p = strtok(NULL, " \n");
            int tag = -1;
            for(int i = 0; i < nr; i++)
            {
                if(strcmp(p, imagine[i].name) == 0)
                {
                    tag = i;
                    break;
                }
            }
            if(tag == -1)
            {
                ///error handle no such image
                free_allimg(nr);
                fprintf(stderr, "ERROR: IMAGE NOT FOUND, Square");
                exit(-1);
            }
            int n = imagine[tag].imag.N, m = imagine[tag].imag.M;
            imagine[tag].imag.img = make_square(imagine[tag].imag.img, n, m);
            imagine[tag].imag.N = imagine[tag].imag.M = (n > m ? n : m);
        }
        else
        if(strcmp(p,"FILTER") == 0)
        {
            p = strtok(NULL, " \n");
            char *end;
            //printf("Alege tipul de filtru: 1.Blur\n2.Gaussian Blur\n3.Sharpen\n4.Laplacian Filter\n5.Emboss: ");
            int filter_type = strtol(p,&end,10);
            p = strtok(NULL, " \n");
            int tag = -1;
            //printf("%s", p);
            for(int i = 0; i < nr; i++)
            {
                if(strcmp(p, imagine[i].name) == 0)
                {
                    tag = i;
                    break;
                }
            }
            if(tag == -1)
            {
                ///error handle no such image
                free_allimg(nr);
                fprintf(stderr, "ERROR: IMAGE NOT FOUND, Filter");
                exit(-1);
            }
            if(0 < filter_type  && filter_type < 6)
               imagine[tag].imag.img = filter_AI(imagine[tag].imag.img, filter_type, imagine[tag].imag.N, imagine[tag].imag.M);
            else
                printf("Numarul trebuie sa fie intre 1 si 5");
        }
        lastg = fgets(s,50,f);
    }
    free(s);
    for(int i = 0; i<nr; i++)
    {
        char *name = malloc(50 * sizeof(char));
        name[0] = '\0';
        strcat(name,imagine[i].name);
        strcat(name,".bmp");
       // printf("%s", s);
        bmp_write(name,imagine[i].imag.img,imagine[i].imag.N, imagine[i].imag.M);
        free(name);
    }
    free_allimg(nr);
    fclose(f);
    return 0;
}