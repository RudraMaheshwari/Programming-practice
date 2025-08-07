#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef enum
{
    PREMIUM,
    REGULAR,
    SAVINGS
} category;

typedef struct node
{
    int id;
    char *name;
    category type;
    struct node *next;
} node;

node *find_middle(node *head)
{
    if (head == NULL || head->next == NULL) {
        return head;
    }
    node *fast = head;
    node *slow = head;
    while (fast != NULL && fast->next != NULL && fast->next->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

node *merge(node *list1, node *list2)
{
    if (list1 == NULL) return list2;
    if (list2 == NULL) return list1;
    
    node *dummy = (node *)malloc(sizeof(node));
    dummy->id = -1;
    dummy->next = NULL;
    node *temp = dummy;
    
    while (list1 != NULL && list2 != NULL)
    {
        if (list1->type < list2->type)
        {
            temp->next = list1;
            temp = list1;
            list1 = list1->next;
        }
        else
        {
            temp->next = list2;
            temp = list2;
            list2 = list2->next;
        }
    }
    
    if (list1 != NULL)
    {
        temp->next = list1;
    }
    if (list2 != NULL)
    {
        temp->next = list2;
    }
    
    return dummy->next;
}

void merge_sort(node **head)
{
    if ((*head) == NULL || (*head)->next == NULL)
    {
        return;
    }
    node *left = *head;
    node *middle = find_middle(*head);
    printf("middle %s\n", middle->name);  // This works fine now
    node *right = middle->next;
    middle->next = NULL;
    merge_sort(&left);
    merge_sort(&right);
    *head = merge(left, right);
}

void display(node *start)
{
    while (start != NULL)
    {
        printf("ID : %d ", start->id);
        printf("NAME : %s ", start->name);
        printf("bank type : %d", start->type);
        printf("\n");
        start = start->next;
    }
}

void enqueue(node **head, node **tail, int cust_id, char *cust_name, category cust_type)
{
    node *newnode = (node *)malloc(sizeof(node));
    newnode->id = cust_id;
    newnode->name = (char *)malloc((strlen(cust_name) + 1) * sizeof(char)); // Fixed memory allocation
    strcpy(newnode->name, cust_name);
    newnode->type = cust_type;
    newnode->next = NULL;
    
    if (*head == NULL)
    {
        *head = newnode;
        *tail = newnode;
    }
    else
    {
        (*tail)->next = newnode;
        *tail = newnode;
    }
    
    merge_sort(head);
}

void dequeue(node **head, node **tail)
{
    if (*head == NULL)
    {
        printf("All served\n");
        return;
    }
    printf("Serving :\n");
    printf("ID : %d ", (*head)->id);
    printf("NAME : %s", (*head)->name);
    printf("bank type : %d", (*head)->type);
    printf("\n");
    *head = (*head)->next;
}

category get_cust(char *str)
{
    if (strcmp(str, "PREMIUM") == 0)
    {
        return PREMIUM;
    }
    if (strcmp(str, "REGULAR") == 0)
    {
        return REGULAR;
    }
    if (strcmp(str, "SAVINGS") == 0)
    {
        return SAVINGS;
    }
}

int main()
{
    node *head = NULL;
    node *tail = NULL;
    int cust_id;
    char *cust_name = (char *)malloc(50 * sizeof(char));
    char *cust_type = (char *)malloc(20 * sizeof(char));
    int nop;
    scanf("%d", &nop);
    
    while (nop--)
    {
        int ch;
        scanf("%d", &ch);
        getchar();
        switch (ch)
        {
        case 1:
            scanf("%d", &cust_id);
            getchar();
            scanf("%[^,]", cust_type);
            getchar();
            getchar();
            scanf("%[^\"]", cust_name);
            getchar();
            int x = get_cust(cust_type);
            enqueue(&head, &tail, cust_id, cust_name, x);
            break;
        case 2:
            dequeue(&head, &tail);
            break;
        case 3:
            display(head);
            break;
        default:
            return 0;
        }
    }
}
