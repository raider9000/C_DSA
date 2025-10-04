//This code has the implementation of Singly Linked List Data Structure in C 

//The basic libraries required for implementing Linked Lists 
#include <stdio.h>
#include <stdlib.h>

//The basic structure of a Singly Linked List cell. This is the procedural C based apprach to create a singly linked list node 
//However for C++ and other oops langugages , the implementation of a node is different and sometimes class based. 

//struct is used to simply create abstarct user-defined datatypes in C and C++
struct Node{
    //The int based data in the linked list cell
    int data;
    //the pointer for the next node in the list , to which the current node is connected 
    struct Node* next;
};

//A simple function to creates a new node and takes in the data as a parameter , finally returning the newly created Node in form of a pointer , which can be assigned
//to a struct Node type pointer in the caller function. 
struct Node* createNode(int data){
    //Simple way to create a new empty node , this node is created by making a pointer named newNode of struct Node type 
    //and then pointed to a memory space using malloc which reserves space in the memory of a single struct Node type ADT

    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));

    //if malloc fails to reserve space in the memory , then we are returning a NULL , which can be handled in the caller function with an error message
    if(newNode == NULL) return NULL;

    //Assigning the data provided by the caller function to the newly created node's data and making the next pointer as null as it is a newly created node.
    newNode -> data = data;
    newNode -> next = NULL;

    //Finally returning the pointer to the caller function , where the caller function can assign it to a pointer. 
    return newNode;

}

//Simple function to create an EmptyNode for temporary nodes to traverse lists
struct Node* createEmptyNode(){
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if(newNode == NULL) return NULL;
    return newNode;
}

//Simple function to print the list in a readable format 
void printList(struct Node** head){

    if(head == NULL){
        printf("\n List Empty. \n");
        return;
    }

    //creating an empty node to traverse the list using the head node pointer to pointer
    struct Node* temp = createEmptyNode();

    //If the temp node is returned as null by the function of creating empty nodes , then the node has failed to create and as a result a simple print
    //statement and return of control  handles this exception
    if(temp == NULL) {printf("Failed to Create Node."); return;}
    printf("\n");
    if(*head == NULL){printf("Empty List."); return ;};
    //simple for loop implementation to traverse through the list 
    for(temp = *head ;temp!=NULL; temp = temp -> next){
        printf("%d -> " , temp->data);
    }printf(" NULL \n"); free(temp);
    //above , the temp pointer is deleted in order to save memory

    return;
}

//Simple function to add a node at the end of the linked List 
void appendNode(struct Node** head , int data){
    
    struct Node* temp = createEmptyNode();
    if(temp == NULL){printf("\nFailed to Create Node."); return;}
    if(*head == NULL){
        *head = temp;
        printf("\nEmpty Head Provided , %d inserted as Head Node.\n" , data);
        return;
    }
    temp = *head;
    while(temp -> next != NULL){
        temp = temp->next;
    }
    struct Node* newNode = createNode(data);
    temp->next = newNode;
    printf("Appended New Node in the end with the data %d" , data);
    return;
    
}

//Simple function to add a new node in the beginning of the List
void insertBeginning(struct Node** head , int data){

    struct Node* temp = createEmptyNode();
    if(temp == NULL){printf("\nFailed to Create Node. \n"); return;}
    
    if(*head == NULL){
        printf("Head Empty , putting value %d in head." , data);
        temp -> data = data;
        temp -> next = NULL;
        *head = temp;
    }

    temp -> data = data;
    temp -> next = *head;
    *head = temp;
    printf("Insertion at beginning Successful.");
    return;
}


//Simple function to insert a node based on index , though linked lists do not work on indexation , we are simply going by counting the nodes 
void insertAtIndex(struct Node** head , int data , int index){
    
    struct Node* temp = createEmptyNode();
    if(temp == NULL){printf("\nFailed to Create Node. \n"); return;}

    if(*head == NULL){
        printf("Head Empty , inserting value %d in head" , data);
        temp -> data = data;
        temp -> next = NULL;
        *head = temp;
        return;
    }
    if(index == 0){
        insertBeginning(head , data);
        return;
    }

    int n = index;

    for(temp = *head ;temp -> next != NULL && n > 0 ; temp = temp -> next , n--);

    if(temp -> next == NULL){
        printf("\n The given index caused an OverFlow , hence added %d as the Last Node. \n" , data);
        struct Node* newNode = createNode(data);
        temp -> next = newNode;
        return;    
    }

    struct Node* newNode = createNode(data);
    newNode -> next = temp -> next;
    temp -> next = newNode;


}

//Simple function to delete every node and its data in the entire list
void dropList(struct Node** head){
    struct Node* prev = createEmptyNode();
    struct Node* curr = createEmptyNode();
    curr = *head;
    while(curr != NULL){
        prev = curr;
        curr = curr -> next;
        free(prev);
    }
    printf("\nDeleted Entire List. \n");
    return;

}

//Simple function to delete the head node and shift the head to the next node in the list 
void deleteHead(struct Node** head){
    struct Node* temp = createEmptyNode();
    if(*head == NULL){
        free(*head);
        printf("\n Empty List provided hence dropped the given empty head node. \n");
        return; 
    }
    temp = *head;
    *head = temp -> next;
    temp -> next = NULL;
    printf("\n deleted Node at head and assigned subsequent node as Head\n");
    free(temp);
    return; 

}

//Simple function to delete the tail node of the List
void deleteTail(struct Node** head){
    struct Node* curr = createEmptyNode();
    struct Node* prev = createEmptyNode();
    if(curr == NULL || prev == NULL){printf("\n Failed to create Node. \n"); return;}

    if(*head == NULL){
        free(*head);
        printf("\n Empty List provided hence dropped the given empty head node. \n");
        return; 
    }

    for(curr = *head ; curr -> next != NULL ; curr = curr -> next ){
        prev = curr;
    }

    prev -> next = NULL; 
    free(curr);
    printf("\n Deleted the tail Node. \n");
    return;

}

//Simple function to delete node at index . But again , Linked Lists are not indexed data structures
void deleteAtIndex(struct Node** head , int index){
    struct Node* curr = createEmptyNode();
    struct Node* prev = createEmptyNode();

    if(curr == NULL || prev == NULL){printf("\n Failed to create Node. \n"); return;}

    if(*head == NULL){
        free(*head);
        printf("\n Empty List provided hence dropped the given empty head node. \n");
        return; 
    }
    if(index == 0){ deleteHead(head); return;};

    int n = index;
    for(curr = *head ; curr -> next != NULL && n > 0 ; curr = curr -> next , n--){
        prev = curr; 
    }
    if(curr -> next == NULL){
        printf("\n Reached Last Index and Deleted Last Node. \n");
        prev -> next = NULL;
        free(curr);
        return;
    }

    prev -> next = curr -> next; 
    curr -> next = NULL; 
    free(curr);
    printf("\n Deleted the node at given Index. \n");
    return; 

}

//The main funciton required to call the other functions for using the linked list.
//The Driver for using the Singly Linked List
int main(){

    struct Node* new = createNode(1);
    printList(&new);
    insertBeginning(&new , 2);
    printList(&new);
    appendNode(&new , 3);
    printList(&new);
    insertAtIndex(&new , 500 , 0);
    printList(&new);
    deleteHead(&new);
    printList(&new);
    deleteTail(&new);
    printList(&new);
    deleteAtIndex(&new , 0);
    printList(&new);
    insertAtIndex(&new , 5090 , 1);
    printList(&new);
    dropList(&new);

    //This is commented out , as an attempt to print list after deleting the list , will cause a segmentation fault in the code.
    //printList(&new);
    return 0;
}