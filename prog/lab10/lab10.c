#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define N 15

static size_t global_duplicates_removed = 0;

int *compress(const int *arr, size_t *size){
    int *res = malloc(N * sizeof(int));
    if(res == NULL) return NULL;

    size_t k = 0;
    for(size_t i = 0; i < N; i++){
        if(i == 0 || arr[i] != arr[i - 1]){
            res[k++] = arr[i];
        }
    }

    int *tmp = realloc(res, k * sizeof(int));
    if(tmp != NULL) res = tmp;

    global_duplicates_removed += N - k;
    *size = k;
    return res;
}

int main(){

    srand(time(NULL));
    int nums[N];

    for(int i = 0; i < N; i++){
        nums[i] = rand()%5 + 1;
        printf("%d ", nums[i]);
    }
    printf("\n");

    size_t size = 0;
    int *res = compress(nums, &size);
    if(res == NULL) return 1;

    for(size_t i = 0; i < size; i++){
        printf("%d ", res[i]);
    }
    printf("\nРозмір: %zu\n", size);
    printf("Видалено дублікатів: %zu\n", global_duplicates_removed);

    free(res);
    return 0;
}