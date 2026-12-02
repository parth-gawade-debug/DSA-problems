#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct node
{
    int PRN;
    char name[20];
    struct node *prev;
    struct node *next;
};
void create_DLL(struct node *head);
void display(struct node *head);
void display_reverse(struct node *head);
void add_in_btw_position(struct node *head);
void del_any_position(struct node *head);
int count_students(struct node *head);
void reverse(struct node *head);
void sort_dll(struct node *head);
int main()
{
    struct node *head;
    head = (struct node *)malloc(sizeof(struct node));
    head -> next = NULL;
    head -> prev = NULL;
    create_DLL(head);
    display(head);
    display_reverse(head);
    printf("\nNumber of students = %d\n", count_students(head));
    add_in_btw_position(head);
    display(head);
    printf("\nNumber of students = %d\n", count_students(head));
    del_any_position(head);
    display(head);
    printf("\nNumber of students = %d\n", count_students(head));
    reverse(head);
    display(head);
    sort_dll(head);
    display(head);
    display_reverse(head);
    return 0;
}
void create_DLL(struct node *head)
{
    struct node *ptr, *last;
    last = head; char ch;
    do
    {
        ptr = (struct node *)malloc(sizeof(struct node));
        printf("Enter PRN :\n");
        scanf("%d", &ptr -> PRN);
        printf("Enter the Name \n");
        scanf("%19s", ptr -> name);
        last -> next = ptr;
        ptr -> prev = last;
        ptr -> next = NULL;
        last = ptr;
        printf("Do you want to continue y/n \n");
        scanf(" %c", &ch);
    }
    while(ch == 'y');
}
void display(struct node *head)
{
    struct node *temp;
    temp = head -> next;
    printf("NULL <--> ");
    while(temp != NULL)
    {
        printf("[%d  %s] <--> ", temp -> PRN, temp -> name);
        temp = temp -> next;
    }
    printf("NULL\n");
}
void display_reverse(struct node *head)
{
    struct node *temp;
    temp = head;
    if(temp -> next == NULL)
    {
        printf("The list is empty.\n");
        return;
    }
    while(temp -> next != NULL)
    {
        temp = temp -> next;
    }
    printf("NULL <--> ");
    while(temp != head)
    {
        printf("[%d  %s] <--> ", temp -> PRN, temp -> name);
        temp = temp -> prev;
    }
    printf("NULL\n");
}
void add_in_btw_position(struct node *head)
{
    struct node *ptr, *temp;
    int pos;
    ptr = (struct node *)malloc(sizeof(struct node));
    printf("Enter PRN :\n");
    scanf("%d", &ptr -> PRN);
    printf("Enter Name :\n");
    scanf("%19s", ptr -> name);
    printf("Enter position where to add new node :\n");
    scanf("%d", &pos);
    int count = 1;
    temp = head;
    while(temp -> next != NULL && count != pos)
    {
        temp = temp -> next;
        count ++;
    }
    ptr -> next = temp -> next;
    ptr -> prev = temp;
    if(temp -> next != NULL)
    {
        temp -> next -> prev = ptr;
    }
    temp -> next = ptr;
}
void del_any_position(struct node *head)
{
    struct node *temp;
    int pos;
    int count = 1;
    printf("Enter position of node to be deleted\n");
    scanf("%d", &pos);
    temp = head -> next;
    while(temp != NULL)
    {
        if(pos == count)
        {
            temp -> prev -> next = temp -> next;
            if(temp -> next != NULL)
            {
                temp -> next -> prev = temp -> prev;
            }
            temp -> next = NULL;
            temp -> prev = NULL;
            free(temp);
            break;
        }
        else
        {
            temp = temp -> next;
            count ++;
        }
    }
}
int count_students(struct node *head)
{
    struct node *temp;
    int count = 0;
    temp = head -> next;
    while(temp != NULL)
    {
        count++;
        temp = temp -> next;
    }
    return count;
}
void reverse(struct node *head)
{
    struct node *p, *q;
    p = NULL;
    q = head -> next;
    if(q != NULL)
    {
        q -> prev = NULL;
    }
    while(q != NULL)
    {
        p = q;
        q = p -> next;
        p -> next = p -> prev;
        p -> prev = q;
    }
    if(p != NULL)
    {
        head -> next = p;
        p -> prev = head;
    }
}
void sort_dll(struct node *head)
{
    int n = count_students(head);
    struct node *curr;
    int tempPRN;
    char tempName[20];
    for(int i = 0; i < n - 1; i++)
    {
        curr = head -> next;
        for(int j = 0; j < n - i - 1; j++)
        {
            if(curr -> PRN > curr -> next -> PRN)
            {
                tempPRN = curr -> PRN;
                curr -> PRN = curr -> next -> PRN;
                curr -> next -> PRN = tempPRN;
                strcpy(tempName, curr -> name);
                strcpy(curr -> name, curr -> next -> name);
                strcpy(curr -> next -> name, tempName);
            }
            curr = curr -> next;
        }
    }
}
