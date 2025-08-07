#include<stdio.h>
#include<stdlib.h>
#include<string.h>

enum passenger{
    VIP,
    SENIOR,
    GENERAL
};

typedef struct{
    int id;
    enum passenger type_p;
    char name[50];
}Passenger;

enum passenger check(char *type){
    if(strcmp(type,"VIP")==0){
        return VIP;
    } else if(strcmp(type,"SENIOR")==0){
        return SENIOR;
    } else if(strcmp(type,"GENERAL")==0){
        return GENERAL;
    } else{
        return -1;
    }
}

char *convert_string(enum passenger type){
    if(type==VIP){
        return "VIP";
    } else if(type==SENIOR){
        return "SENIOR";
    } else if(type==GENERAL){
        return "GENERAL";
    } else{
        return NULL;
    }
}

void bubble_sort(Passenger *queue, int queue_size){
    if(queue_size<= 1){
        return;
    }
    for(int i =0;i<queue_size;i++){
        for(int j=0;j<queue_size-1-i;j++){
            if(queue[j].type_p > queue[j+1].type_p){
                Passenger temp = queue[j];
                queue[j]= queue[j+1];
                queue[j+1] = temp;
            }
        }
    }
}

void enqueue(Passenger *passenger,Passenger *queue,int *front,int *rear,int *queue_size){
    if(*rear == (*queue_size)-1){
        printf("Overflow\n");
        return;
    } else if ( *front == -1 && *rear == -1){
        *front = *rear = 0;
        queue[*rear] = *passenger;
    } else{
        (*rear)++;
        queue[*rear] = *passenger;      
    }
    bubble_sort(queue,((*rear)-*(front) +1));
    // printf("Element inserted in Queue.\n");
}

void dequeue(Passenger *queue, int *front, int *rear){
    if(*front == -1 && *rear == -1){
        printf("Underflow.\n");
        return;
    } else if(*front == *rear){
        printf("Serving Passenger:\n");
        printf("ID: %d, Name: %s, Type:%s\n",queue[*front].id,queue[*front].name,convert_string(queue[*front].type_p));
        *front = *rear = -1;
    } else{
        printf("Serving Passenger:\n");
        printf("ID: %d, Name: %s, Type:%s\n",queue[*front].id,queue[*front].name,convert_string(queue[*front].type_p));
        (*front)++;
    }
}

void display(Passenger *queue, int *front,int *rear){
    if(*front ==-1 && *rear == -1){
        printf("Underflow.\n");
        return;
    }
    printf("Waiting Passsenger:\n");
    for(int i= *front;i<(*rear)+1;i++){
        printf("ID: %d, Name: %s, Type:%s\n",queue[i].id,queue[i].name,convert_string(queue[i].type_p));
    }
}

int main(){
    int choice,no_of_operations,front = -1,rear =-1;
    printf("Enter No of operations:\n");
    scanf("%d",&no_of_operations);
    Passenger *queue = (Passenger *)malloc(no_of_operations * sizeof(Passenger));
    if(!queue){
        return 1;
    }
    char *type = (char *)malloc(20 * sizeof(char));
    Passenger passenger;
    while(no_of_operations){
        scanf("%d",&choice);
        switch(choice){
            case 1:
            scanf(",%d,%[^,],\"%[^\"]\";",&passenger.id,type,passenger.name);
            passenger.type_p = check(type);
            enqueue(&passenger,queue,&front,&rear,&no_of_operations);
            break;
            case 2:
            dequeue(queue,&front,&rear);
            break;
            case 3:
            display(queue,&front,&rear);
            break;
            default:
            printf("Invalid Choice..!");
            break;
        }
        no_of_operations--;
    }
}