#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node *next;
} Node;

Node *create_node(int value) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->data = value;
    new_node->next = NULL;
    return new_node;
}

void display(Node *head) {
    Node *temp = head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

Node *parse_input(char *input_string) {
    Node *head = NULL;
    Node *temp = NULL;
    int index = 0;
    while (input_string[index] != '\0') {
        if ((input_string[index] >= '0' && input_string[index] <= '9') || input_string[index] == '-') {
            int number = 0, is_negative = 1;
            if (input_string[index] == '-') {
                is_negative = -1;
                index++;
            }
            while (input_string[index] >= '0' && input_string[index] <= '9') {
                number = number * 10 + (input_string[index] - '0');
                index++;
            }
            Node *new_node = create_node(number * is_negative);
            if (head == NULL) {
                head = temp = new_node;
            } else {
                temp->next = new_node;
                temp = temp->next;
            }
        } else {
            index++;
        }
    }
    return head;
}

Node *merge(Node *left, Node *right) {
    Node *dummy = create_node(-1);
    Node *temp = dummy;
    while (left != NULL && right != NULL) {
        if (left->data < right->data) {
            temp->next = left;
            temp = temp->next;
            left = left->next;
        } else {
            temp->next = right;
            temp = temp->next;
            right = right->next;
        }
    }
    while (left != NULL) {
        temp->next = left;
        temp = temp->next;
        left = left->next;
    }
    while (right != NULL) {
        temp->next = right;
        temp = temp->next;
        right = right->next;
    }
    Node *result = dummy->next;
    free(dummy); // Free the dummy node to avoid memory leak
    return result;
}

Node *find_mid(Node *head) {
    Node *slow = head;
    Node *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

Node *merge_sort(Node *head) {
    if (head == NULL || head->next == NULL) {
        return head;
    }
    Node *mid = find_mid(head);
    Node *left = head;
    Node *right = mid->next;
    mid->next = NULL;
    left = merge_sort(left);
    right = merge_sort(right);
    Node *result = merge(left, right);
    return result;
}

void free_list(Node *head) {
    Node *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    char *input_list = (char *)malloc(1024 * sizeof(char));
    if (!input_list) {
        return 1;
    }
    scanf("%[^\n]", input_list);
    getchar();
    Node *linked_list = parse_input(input_list);
    printf("Original List: ");
    display(linked_list);
    linked_list = merge_sort(linked_list);
    printf("Sorted List: ");
    display(linked_list);
    free_list(linked_list); // Free the linked list to avoid memory leak
    free(input_list);
    return 0;
}
