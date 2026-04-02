#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int *lista, *orig;
void Citire(int *n, char a[20])
{
    FILE *f;
    f = fopen(a, "r");
    fscanf(f, "%d", n);
    lista = (int*)malloc(sizeof(int)*(*n));
    orig = (int*)malloc(sizeof(int)*(*n));
    int i;
    for(i=0; i<*n; i++)
    {
        fscanf(f, "%d", &lista[i]);
    }
    fclose(f);

}
int ListaRandom(int n, char a[101])
{
    FILE *f;
    f = fopen(a, "w");
    int i, x; srand(time(NULL));
    fprintf(f, "%d\n", n);
    for(i=0; i<n; i++)
    {
        x = rand()%1000000;
        fprintf(f, "%d ", x);
        if((i+1)%100==0) fprintf(f, "\n");
    }
    fflush(f);
    fclose(f);

}
void Afisare(int n, int *lista, char *a, double timp)
{
    int *i;
    FILE *f;
    f = fopen(a, "a");
    fprintf(f, "\n");
    fprintf(f, "Timp Executie: %.7f secunde.\n\n", timp);
    fclose(f);
}
int Resetare(int n, int *lista, int *orig)
{
    int i;
    for(i=0; i<n; i++)
        lista[i]=orig[i];
}
//BubbleSort
int BubbleSort(int n, int *lista, int c)
{
    int *i, aux, ok=0;
    struct timespec start, end;
    timespec_get(&start, TIME_UTC);
    if(c==1)
    {
        while(ok==0)
        {
            ok=1;
            for(i=lista; i<lista+n-1; i++)
            {
                if(*i>*(i+1))
                {
                    aux=*i;
                    *i=*(i+1);
                    *(i+1)=aux;
                    ok = 0;
                }
            }
        }
    }else if(c==2)
    {
        while(ok==0)
        {
            ok=1;
            for(i=lista; i<lista+n-1; i++)
            {
                if(*i<*(i+1))
                {
                    aux=*i;
                    *i=*(i+1);
                    *(i+1)=aux;
                    ok = 0;
                }
            }
        }
    }
    timespec_get(&end, TIME_UTC);
    printf("\n");
    double sec = (double)(end.tv_sec-start.tv_sec);
    double nanosec = (double)(end.tv_nsec-start.tv_nsec)/1000000000.0;
    Afisare(n, lista, "RBubbleSort.txt", (double)(sec+nanosec));
}
//SelectionSort
int SelectionSort(int n, int *lista, int c)
{
    int aux, *min, *i, *j;
    struct timespec start, end;
    timespec_get(&start, TIME_UTC);
    if(c==1)
    {
        for(i=lista; i<lista+n; i++)
        {
            min=i;
            for(j=i+1; j<lista+n; j++)
            {
                if(*min>*j)
                {
                    min = j;
                }  
            }
            if(min!=i)
            {
                aux = *i;
                *i = *min;
                *min = aux;
            }
        }
    }else if(c==2)
    {
        for(i=lista; i<lista+n; i++)
        {
            min=i;
            for(j=i+1; j<lista+n; j++)
            {
                if(*min<*j)
                {
                    min = j;
                }  
            }
            if(min!=i)
            {
                aux = *i;
                *i = *min;
                *min = aux;
            }
        }
    }
    timespec_get(&end, TIME_UTC);
    printf("\n");
    double sec = (double)(end.tv_sec-start.tv_sec);
    double nanosec = (double)(end.tv_nsec-start.tv_nsec)/1000000000.0;
    Afisare(n, lista, "RSelectionSort.txt", (double)(sec+nanosec));
}
//InsertionSort
int InsertionSort(int n, int *lista, int c)
{
    int *i, *j, aux;
    struct timespec start, end;
    timespec_get(&start, TIME_UTC);
    if(c==1)
    {
        for(i = lista+1; i<lista+n; i++)
        {
            aux = *i;
            for(j=i-1; j>=lista && *j>aux; j--)
            {
                *(j+1)=*j;
            }
            *(j+1)=aux;
        }
    }else if(c==2)
    {
        for(i = lista+1; i<lista+n; i++)
        {
            aux = *i;
            for(j=i-1; j>=lista && *j<aux; j--)
            {
                *(j+1)=*j;
            }
            *(j+1)=aux;
        }
    }
    timespec_get(&end, TIME_UTC);
    printf("\n");
    double sec = (double)(end.tv_sec-start.tv_sec);
    double nanosec = (double)(end.tv_nsec-start.tv_nsec)/1000000000.0;
    Afisare(n, lista, "RInsertionSort.txt", (double)(sec+nanosec));
}
//ShellSort
int ShellSort(int n, int *lista, int c)
{
    int i, j, k, aux;
    struct timespec start, end;
    timespec_get(&start, TIME_UTC);
    if(c==1)
    {
        for(i = n/2; i>0; i /= 2)
        {
            for(j=i; j<n; j++)
            {
                aux = lista[j];
                for(k=j; k>=i && lista[k-i]>aux; k-=i)
                {
                    lista[k]=lista[k-i];
                }
                lista[k]=aux;
            }
        }
    }else if(c==2)
    {
        for(i = n/2; i>0; i /= 2)
        {
            for(j=i; j<n; j++)
            {
                aux = lista[j];
                for(k=j; k>=i && lista[k-i]<aux; k-=i)
                {
                    lista[k]=lista[k-i];
                }
                lista[k]=aux;
            }
        }
    }
    timespec_get(&end, TIME_UTC);
    printf("\n");
    double sec = (double)(end.tv_sec-start.tv_sec);
    double nanosec = (double)(end.tv_nsec-start.tv_nsec)/1000000000.0;
    Afisare(n, lista, "RShellSort.txt", (double)(sec+nanosec));
}
//QuickSort
int PQS(int *lista, int p, int u, int c)
{
    int random = p+rand()%(u-p+1);
    int temp = lista[random];
    lista[random]=lista[u];
    lista[u]=temp;
    int i = p-1, j, piv = lista[u], aux;
    if(c==1)
    {
        for(j=p; j<u; j++)
        {
            if(lista[j]<piv)
            {
                i++;
                aux=lista[i];
                lista[i]=lista[j];
                lista[j]=aux;
            }
        }
    }else if (c==2){
    for(j=p; j<u; j++)
    {
        if(lista[j]>piv)
        {
            i++;
            aux=lista[i];
            lista[i]=lista[j];
            lista[j]=aux;
        }
    }
    }
    aux = lista[i+1];
    lista[i+1]=lista[u];
    lista[u]=aux;
    return (i+1);
}
void QSort(int *lista, int p, int u, int c)
{
    while (p < u)
    {   
        int i_pivot = PQS(lista, p, u, c);
        if (i_pivot - p < u - i_pivot)
        {
            QSort(lista, p, i_pivot - 1, c);
            p = i_pivot + 1; 
        }
        else
        {
            QSort(lista, i_pivot + 1, u, c);
            u = i_pivot - 1; 
        }
    }
}
int QuickSort(int n, int *lista, int c)
{
    struct timespec start, end;
    timespec_get(&start, TIME_UTC);
    QSort(lista, 0, n-1, c);
    timespec_get(&end, TIME_UTC);
    printf("\n");
    double sec = (double)(end.tv_sec-start.tv_sec);
    double nanosec = (double)(end.tv_nsec-start.tv_nsec)/1000000000.0;
    Afisare(n, lista, "RQuickSort.txt", (double)(sec+nanosec));
}
int main()
{
    srand(time(NULL));
    int n, choice, i;
    printf("Faceti-va alegerea:\n1.BubbleSort\n2.SelectionSort\n3.InsertionSort\n4.ShellSort\n5.QuickSort\n");
    scanf("%d", &choice);
    switch(choice)
    {
        case 1:
        {
            fclose(fopen("RBubbleSort.txt", "w"));
            char test[20];
            for(i=1; i<=10; i++)
            {
                sprintf(test, "test%d.txt", i);
                Citire(&n, test);
                Resetare(n, orig, lista);
                if(n<=200000)
                {
                    FILE *f;
                    f = fopen("RBubbleSort.txt", "a");
                    fprintf(f, "Testul %d (In Ordinea: Sortat, Semi-Sortat, Descrescator):\n", i);
                    fclose(f);
                    BubbleSort(n, lista, 1);
                    Resetare(n, lista, orig);
                    BubbleSort(n/2, lista, 1);
                    Resetare(n, lista, orig);
                    BubbleSort(n, lista, 2);
                }
                free(lista); free(orig);
                lista = NULL; orig = NULL;
            }
            break;
        }
        case 2:
        {
            fclose(fopen("RSelectionSort.txt", "w"));
            char test[20];
            for(i=1; i<=10; i++)
            {
                sprintf(test, "test%d.txt", i);
                Citire(&n, test);
                Resetare(n, orig, lista);
                if(n<=250000)
                {
                    FILE *f;
                    f = fopen("RSelectionSort.txt", "a");
                    fprintf(f, "Testul %d (In Ordinea: Sortat, Semi-Sortat, Descrescator):\n", i);
                    fclose(f);
                    SelectionSort(n, lista, 1);
                    Resetare(n, lista, orig);
                    SelectionSort(n/2, lista, 1);
                    Resetare(n, lista, orig);
                    SelectionSort(n, lista, 2);

                }
                free(lista); free(orig);
                lista = NULL; orig = NULL;
            }
            break;
        }
        case 3:
        {
            fclose(fopen("RInsertionSort.txt", "w"));
            char test[20];
            for(i=1; i<=10; i++)
            {
                sprintf(test, "test%d.txt", i);
                Citire(&n, test);
                Resetare(n, orig, lista);
                if(n<=300000)
                {
                    FILE *f;
                    f = fopen("RInsertionSort.txt", "a");
                    fprintf(f, "Testul %d (In Ordinea: Sortat, Semi-Sortat, Descrescator):\n", i);
                    fclose(f);
                    InsertionSort(n, lista, 1);
                    Resetare(n, lista, orig);
                    InsertionSort(n/2, lista, 1);
                    Resetare(n, lista, orig);
                    InsertionSort(n, lista, 2);
                }
                free(lista); free(orig);
                lista = NULL; orig = NULL;
            }
            break;
        }
        case 4:
        {
            fclose(fopen("RShellSort.txt", "w"));
            char test[20];
            for(i=1; i<=10; i++)
            {
                sprintf(test, "test%d.txt", i);
                Citire(&n, test);
                Resetare(n, orig, lista);
                FILE *f;
                f = fopen("RShellSort.txt", "a");
                fprintf(f, "Testul %d (In Ordinea: Sortat, Semi-Sortat, Descrescator):\n", i);
                fclose(f);
                ShellSort(n, lista, 1);
                Resetare(n, orig, lista);
                ShellSort(n/2, lista, 1);
                Resetare(n, orig, lista);
                ShellSort(n, lista, 2);
                free(lista); free(orig);
                lista = NULL; orig = NULL;
            }
            break;
        }
        case 5:
        {
            fclose(fopen("RQuickSort.txt", "w"));
            char test[20];
            for(i=1; i<=10; i++)
            {
                sprintf(test, "test%d.txt", i);
                Citire(&n, test);
                Resetare(n, orig, lista);
                FILE *f;
                f = fopen("RQuickSort.txt", "a");
                fprintf(f, "Testul %d (In Ordinea: Sortat, Semi-Sortat, Descrescator):\n", i);
                fclose(f);
                QuickSort(n, lista, 1);
                Resetare(n, orig, lista);
                QuickSort(n/2, lista, 1);
                Resetare(n, orig, lista);
                QuickSort(n, lista, 2);
                free(lista); free(orig);
                lista = NULL; orig = NULL;
            }
            break;
        }
        default:
        {
            return 0;
            break;
        }

    }
    free(lista); free(orig);
}