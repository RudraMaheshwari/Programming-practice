#include<stdio.h>
#include<stdlib.h>
#include<string.h>
 
void sort(int* array,int size)
{
    for(int i=0;i<size-1;i++)
    {
        for(int j=0;j<size-1-i;j++)
        {
            if(array[j]>array[j+1])
            {
                int temp=array[j];
                array[j]=array[j+1];
                array[j+1]=temp;
            }
        }
    }
}
 
int solve(int* array,int size,int target)
{
    int boolArray[size];
    for(int i=0;i<size;i++)
    {
        boolArray[i]=0;
    }
   
    int count=0;
    for(int i=0;i<size;i++)
    {
        //if (boolArray[i] == 1 || array[i]==array[i-1]) continue  ...&& array[j]!=array[j-1];
        if (array[i]==array[i-1]) continue;
        for(int j=i+1;j<size;j++)
        {
            if(array[i] * array[j] == target && boolArray[j]==0  && boolArray[i]==0)
            {
               
                    printf("(%d, %d)\n",array[i],array[j]);
                    count++;
                    boolArray[i]=1;
                    boolArray[j]=1;
                    break;
            }
        }
    }
    return count;
}
int main()
{
 
    int size;
    printf("Enter size: \n");
    scanf("%d",&size);
    int *array=(int*)malloc(sizeof(int)*100);
    for(int i=0;i<size;i++)
    {
        scanf("%d",&array[i]);
 
    }
    int target;
    printf("enter target: ");
    scanf("%d",&target);
    sort(array,size);
    // printf("Sorted array: \n");
    // for(int i=0;i<size;i++)
    // {
    //     printf("%d ",array[i]);
    // }
    // printf("\n");
 
    int ans=solve(array,size,target);
    printf("Ans : %d\n",ans);
    return 0;
 
 
}