#include<stdio.h>
#include<stdlib.h>
typedef struct {
    int num;
    int freq;
}Map;
int findFreq(Map *mp,int size,int num){
    for(int i=0;i<size;i++){
        if(mp[i].num==num)
            return mp[i].freq;
    }
    return -1;
}
int mp_search(Map *mp,int size,int num){
    for(int i=0;i<size;i++){
        if(mp[i].num==num)
            return i;
    }
    return -1;
}
int main(){
    int num;
    char ch;
    int *arr = (int *)malloc(100 * sizeof(int));
    int arrIdx = 0;
    printf("Enter values in array: \n");
    while ((scanf("%d", &num)) == 1)
    {
        arr[arrIdx++] = num;
        if ((ch = getchar()) == '\n')
            break;
    }
    int k;
    printf("Enter k : ");
    scanf("%d", &k);
    int size = arrIdx;
    printf("Array:\n");
    for (int i = 0; i < size; i++)
    {
        printf("%d ", arr[i]);
    }
    int max=0;
    for(int i=0;i<size;i++){
        if(arr[i]>max)
            max=arr[i];
    }
    Map *map=(Map *)malloc(size*sizeof(Map));
    for(int i=0;i<size;i++){
        map[i].freq=0;
    }
    int mapIdx=0;
    printf("\nOutput: \n");
    for(int i=0;i<size;i++){
        if(arr[i]==0)
            continue;
        if(k%arr[i]==0){
            int index=k/arr[i];
            int val=findFreq(map,mapIdx,index);
            if(val!=-1){
                while(val--){
                    printf("%d,%d\n",index,arr[i]);
                }
            }
            else{
                int idx=mp_search(map,mapIdx,arr[i]);
                if(idx==-1){
                    map[mapIdx].num=arr[i];
                    map[mapIdx].freq=1;
                    mapIdx++;
                }
                else{
                    map[idx].freq++;
                }
            }
        }
    }
    return 0;
}