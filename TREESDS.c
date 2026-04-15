//Priority Queue using SLL

#include <stdio.h>
#include <stdlib.h>
struct node 
{
	int priority;
    int data;
    struct node* next;
};
struct node* head=NULL;
void enqueue(int priority,int data) 
{
    struct node* newnode;
	newnode = malloc(sizeof(struct node));
    newnode->data=data;
    newnode->priority=priority;
    newnode->next=NULL;
    if(head==NULL || priority<head->priority) 
	{
        newnode->next=head;
        head=newnode;
    }
    else 
	{
        struct node* temp=head;
        while(temp->next!=NULL && temp->next->priority<=priority) 
		{
            temp=temp->next;
        }
        newnode->next=temp->next;
        temp->next=newnode;
    }
}
void dequeue() 
{
    if (head==NULL) 
	{
        printf("Queue is empty\n");
        return;
    }
    struct node* temp=head;
    printf("Deleted element = %d\n",head->data);
    head=head->next;
    free(temp);
}

void display() 
{
    struct node* temp=head;
    while (temp!=NULL)
	{
        printf("(P=%d, %d ) -> ",temp->priority,temp->data);
        temp=temp->next;
    }
    printf("NULL\n");
}

int main() 
{
    int ch,priority,data;
    while(1)
	{
		
        printf("1.Enqueue\n2.Dequeue\n3.Display\n4.Exit\n");
        printf("Enter your choice:\n");
        scanf("%d",&ch);
        switch(ch)
		{
            case 1:
                printf("Enter priority and data :\n");
                scanf("%d %d",&priority,&data);
                enqueue(priority,data);
                break;
            case 2:
                dequeue();
                break;
            case 3:
                display();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}



//// AVL Tree Implementation
#include <stdio.h>
#include <stdlib.h>
struct node
{
    struct node *left;
    int data;
    struct node *right;
    int height;
};
struct node *root = NULL;
int max(int a,int b)
{
    return (a>b)?a:b;
}
int height(struct node *n)
{
    if(n==NULL)
        return 0;
    return n->height;
}
struct node* create(int val)
{
    if(root != NULL)
    {
        printf("Root already created. Cannot create root again.\n");
        return NULL;
    }
    struct node *newnode = (struct node*)malloc(sizeof(struct node));
    if(newnode == NULL)
    {
        printf("Error: Memory allocation failed.\n");
        return NULL;
    }
    newnode->data = val;
    newnode->left = NULL;
    newnode->right = NULL;
    newnode->height = 1;
    printf("Root Node with value %d created successfully.\n", val);
    root = newnode;
    return newnode;
}
int getBalance(struct node *n)
{
    if(n==NULL)
        return 0;
    return height(n->left) - height(n->right);
}
struct node* rightRotate(struct node *y)
{
    struct node *x = y->left;
    struct node *T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(height(y->left),height(y->right)) + 1;
    x->height = max(height(x->left),height(x->right)) + 1;
    printf("Right Rotation performed on node %d.\n", y->data);
    return x;
}
struct node* leftRotate(struct node *x)
{
    struct node *y = x->right;
    struct node *T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(height(x->left),height(x->right)) + 1;
    y->height = max(height(y->left),height(y->right)) + 1;
    printf("Left Rotation performed on node %d.\n", x->data);
    return y;
}

struct node* insertAVL(struct node *node,int val)
{
    if(node==NULL)
    {
        struct node *newnode = (struct node*)malloc(sizeof(struct node));
        if(newnode==NULL)
        {
            printf("Error: Memory allocation failed.\n");
            return NULL;
        }
        newnode->data = val;
        newnode->left = NULL;
        newnode->right = NULL;
        newnode->height = 1;
        printf("Node %d inserted successfully.\n", val);
        return newnode;
    }
    if(val < node->data)
        node->left = insertAVL(node->left,val);
    else if(val > node->data)
        node->right = insertAVL(node->right,val);
    else
    {
        printf("Duplicate value not allowed in AVL Tree.\n");
        return node;
    }
    node->height = 1 + max(height(node->left),height(node->right));
    int balance = getBalance(node);
    if(balance > 1 && val < node->left->data)
        return rightRotate(node);
    if(balance < -1 && val > node->right->data)
        return leftRotate(node);

    if(balance > 1 && val > node->left->data)
    {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if(balance < -1 && val < node->right->data)
    {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}
void insert(int val)
{
    if(root==NULL)
    {
        printf("AVL Tree is empty. Please create the root node first.\n");
        return;
    }
    root = insertAVL(root,val);
}
void preorder(struct node *root)
{
    if(root==NULL)
        return;
    printf("%d ",root->data);
    preorder(root->left);
    preorder(root->right);
}
void inorder(struct node *root)
{
    if(root==NULL)
        return;
    inorder(root->left);
    printf("%d ",root->data);
    inorder(root->right);
}
void postorder(struct node *root)
{
    if(root==NULL)
        return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ",root->data);
}
int main()
{
    int ch,val;
    while(1)
    {
        printf("\nAVL Tree\n");
        printf("1. Create Root Node\n");
        printf("2. Insert Node\n");
        printf("3. Preorder Traversal\n");
        printf("4. Inorder Traversal\n");
        printf("5. Postorder Traversal\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&ch);

        switch(ch)
        {
            case 1:
                printf("Enter value to Create root node: ");
                scanf("%d",&val);
                create(val);
                break;
            case 2:
                printf("Enter value to insert: ");
                scanf("%d",&val);
                insert(val);
                break;
            case 3:
                if(root==NULL)
                {
                    printf("AVL Tree is empty. No nodes available for traversal.\n");
                    break;
                }
                printf("Preorder Traversal elements are: ");
                preorder(root);
                printf("\n");
                break;
            case 4:
                if(root==NULL)
                {
                    printf("AVL Tree is empty. No nodes available for traversal.\n");
                    break;
                }
                printf("Inorder Traversal elements are: ");
                inorder(root);
                printf("\n");
                break;
            case 5:
                if(root==NULL)
                {
                    printf("AVL Tree is empty. No nodes available for traversal.\n");
                    break;
                }
                printf("Postorder Traversal elements are: ");
                postorder(root);
                printf("\n");
                break;
            case 6:
                printf("Program terminated successfully.\n");
                exit(0);
            default:
                printf("Invalid choice entered. Please select a valid option from the menu.\n");
        }
    }
    return 0;
}



//Heap Sort Implementation
#include <stdio.h>
void heapify(int arr[],int n,int i)
{
//	Index : 	0 	1	2	3	4	5	6	7
//	Element :	35	33	42	10	14	19	27	44
//	n=8
    int largest=i;//i=n/2-1=>4-1=3=>at index 3 means value is 10
    int left=2*i+1; //left =7 index => at index 7 means value is 44
    int right=2*i+2; //Right =8 index => index does not exist
//      7<8=true          44>10=true
    if(left<n && arr[left]>arr[largest])
    {
        largest=left;//now largest variable will be updated with 44 index 7 in place of 10.
    }	
//    8<8    false			
    if(right<n && arr[right]>arr[largest])
    {
        largest=right;
    }
    if(largest!=i)
    {
        int temp=arr[i];
        arr[i]=arr[largest];
        arr[largest]=temp;
        
        heapify(arr,n,largest);
    }
}
void heapSort(int arr[],int n)
{
    int i;
    for(i=n/2-1;i>=0;i--)//finding i value 8/2-1=4-1=3
    {
        heapify(arr,n,i);
    }
    for(i=n-1;i>0;i--)
    {
        int temp=arr[0];
        arr[0]=arr[i];
        arr[i]=temp;
        
        heapify(arr,i,0);
    }
}
int main()
{
	int i,n;
	printf("Enter size of an array:\n");
    scanf("%d",&n);
    int arr[n];
    printf("Enter %d elements into array:\n",n);
    for(i=0;i<n;i++)
    {
        scanf("%d",&arr[i]);
    }
    heapSort(arr,n);
    printf("Sorted elements (Strongest to Weakest):");
    for(i=n-1;i>=0;i--)
    {
        printf("%d ",arr[i]);
    }
    return 0;
}




//Heap Sort
#include <stdio.h>
void heapify(int arr[],int n,int i)
{
    int largest=i;
    int left=2*i+1;
    int right=2*i+2;
    if(left<n && arr[left]>arr[largest])
    {
        largest=left;
    }		
    if(right<n && arr[right]>arr[largest])
    {
        largest=right;
    }
    if(largest!=i)
    {
        int temp=arr[i];
        arr[i]=arr[largest];
        arr[largest]=temp;
        
        heapify(arr,n,largest);
    }
}
void heapSort(int arr[],int n)
{
    int i;
    for(i=n/2-1;i>=0;i--)
    {
        heapify(arr,n,i);
    }
    for(i=n-1;i>0;i--)
    {
        int temp=arr[0];
        arr[0]=arr[i];
        arr[i]=temp;
        heapify(arr,i,0);
    }
}
int main()
{
	int i,n;
	printf("Enter size of an array:\n");
    scanf("%d",&n);
    int arr[n];
    printf("Enter %d elements into array:\n",n);
    for(i=0;i<n;i++)
    {
        scanf("%d",&arr[i]);
    }
    heapSort(arr,n);
    printf("Sorted elements (Strongest to Weakest):");
    for(i=n-1;i>=0;i--)
    {
        printf("%d ",arr[i]);
    }
    return 0;
}



////Binary Search Tree updated code
#include <stdio.h>
#include <stdlib.h>
struct node
{
    struct node *left;
    int data;
    struct node *right;
};
struct node *root = NULL;
int deleted = 0;
struct node* create(int val)
{
    if(root != NULL)
    {
        printf("Root already created. Cannot create root again.\n");
        return NULL;
    }
    struct node *newnode = (struct node*)malloc(sizeof(struct node));
    if(newnode == NULL)
    {
        printf("Error: Memory allocation failed.\n");
        return NULL;
    }
    newnode->data = val;
    newnode->left = NULL;
    newnode->right = NULL;
    printf("Root Node with value %d created successfully.\n", val);
    root = newnode;
    return newnode;
}
void insert(int val)
{
    if(root == NULL)
    {
        printf("BST is empty. Please create the root node first.\n");
        return;
    }
    struct node *newnode = (struct node*)malloc(sizeof(struct node));
    if(newnode == NULL)
    {
        printf("Error: Memory allocation failed.\n");
        return;
    }
    newnode->data = val;
    newnode->left = NULL;
    newnode->right = NULL;
    struct node *temp = root;
    struct node *parent = NULL;
    while(temp != NULL)
    {
        parent = temp;
        if(val < temp->data)
            temp = temp->left;
        else if(val > temp->data)
            temp = temp->right;
        else
        {
            printf("Duplicate value not allowed in BST.\n");
            free(newnode);
            return;
        }
    }
    if(val < parent->data)
    {
        parent->left = newnode;
        printf("Node %d inserted to the LEFT of node %d.\n", val, parent->data);
    }
    else
    {
        parent->right = newnode;
        printf("Node %d inserted to the RIGHT of node %d.\n", val, parent->data);
    }
}
void preorder(struct node *root)
{
    if(root == NULL)
    {
        printf("Tree is empty. Please create the root node first.\n");
        return;
    }
    printf("%d ", root->data);
    if(root->left != NULL)
        preorder(root->left);
    if(root->right != NULL)
        preorder(root->right);
}
void inorder(struct node *root)
{
    if(root == NULL)
    {
        printf("Tree is empty. Please create the root node first.\n");
        return;
    }
    if(root->left != NULL)
        inorder(root->left);
    printf("%d ", root->data);
    if(root->right != NULL)
        inorder(root->right);
}
void postorder(struct node *root)
{
    if(root == NULL)
    {
        printf("Tree is empty. Please create the root node first.\n");
        return;
    }
    if(root->left != NULL)
        postorder(root->left);
    if(root->right != NULL)
        postorder(root->right);
    printf("%d ", root->data);
}
void search(int val)
{
    if(root == NULL)
    {
        printf("BST is empty. Search operation cannot be performed.\n");
        return;
    }
    struct node *temp = root;
    while(temp != NULL)
    {
        if(val == temp->data)
        {
            printf("Value %d found in BST.\n", val);
            return;
        }
        else if(val < temp->data)
            temp = temp->left;
        else
            temp = temp->right;
    }
    printf("Value %d not found in BST.\n", val);
}
struct node* findMin(struct node *temp)
{
    if(temp == NULL)
        return NULL;
    while(temp->left != NULL)
        temp = temp->left;
    return temp;
}
struct node* findMax(struct node *temp)
{
    if(temp == NULL)
        return NULL;
    while(temp->right != NULL)
        temp = temp->right;
    return temp;
}
struct node* deleteNode(struct node *root, int val)
{
    if(root == NULL)
    {
        return NULL;
    }
    if(val < root->data)
        root->left = deleteNode(root->left, val);
    else if(val > root->data)
        root->right = deleteNode(root->right, val);
    else
    {
    	deleted = 1;
        if(root->left == NULL && root->right == NULL)
        {
            free(root);
            return NULL;
        }
        else if(root->left == NULL)
        {
            struct node *temp = root->right;
            free(root);
            return temp;
        }
        else if(root->right == NULL)
        {
            struct node *temp = root->left;
            free(root);
            return temp;
        }
        else
        {
            struct node *temp = findMin(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data);
        }
    }
    return root;
}
int main()
{
    int ch, val;
    while(1)
	{
        printf("\nBinary Search Tree Menu\n");
        printf("1. Create Root Node\n");
        printf("2. Insert Node\n");
        printf("3. Preorder Traversal\n");
        printf("4. Inorder Traversal\n");
        printf("5. Postorder Traversal\n");
        printf("6. Search Node\n");
        printf("7. Delete Node\n");
        printf("8. Find Minimum\n");
        printf("9. Find Maximum\n");
        printf("10. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                printf("Enter value to Create root node: ");
                scanf("%d",&val);
                create(val);
                break;
            case 2:
                printf("Enter value to insert: ");
                scanf("%d",&val);
                insert(val);
                break;
            case 3:
                if(root == NULL)
                {
                    printf("BST is empty. No nodes available for traversal.\n");
                    break;
                }
                printf("Preorder node Traversal elements are: ");
                preorder(root);
                printf("\n");
                break;
            case 4:
                if(root == NULL)
                {
                    printf("BST is empty. No nodes available for traversal.\n");
                    break;
                }
                printf("Inorder node Traversal elements are: ");
                inorder(root);
                printf("\n");
                break;
            case 5:
                if(root == NULL)
                {
                    printf("BST is empty. No nodes available for traversal.\n");
                    break;
                }
                printf("Postorder node Traversal elements are: ");
                postorder(root);
                printf("\n");
                break;
            case 6:
                printf("Enter value to search: ");
                scanf("%d",&val);
                search(val);
                break;
			case 7:
			    printf("Enter value to delete: ");
			    scanf("%d",&val);
				deleted = 0;
				root = deleteNode(root,val);
				if(deleted)
				    printf("Node %d deleted successfully.\n", val);
				else
				    printf("Value %d not found in BST.\n", val);
			    break;
            case 8:
                if(root == NULL)
                {
                    printf("BST is empty. Cannot find minimum value.\n");
                    break;
                }
                printf("Minimum value in BST is: %d\n", findMin(root)->data);
                break;
            case 9:
                if(root == NULL)
                {
                    printf("BST is empty. Cannot find maximum value.\n");
                    break;
                }
                printf("Maximum value in BST is: %d\n", findMax(root)->data);
                break;
            case 10:
                printf("Program terminated successfully.\n");
                exit(0);
            default:
                printf("Invalid choice entered. Please select a valid option from the menu.\n");
        }
    }
    return 0;
}


//Division Method hasing
#include <stdio.h>
#include <stdlib.h>
#define SIZE 10

int table[SIZE];
int key,idx,i,ch;
void insert()
{
    printf("Enter key: ");
    scanf("%d",&key);

    idx = key % SIZE;

    if(table[idx] == -1)
    {
        table[idx] = key;
        printf("Inserted at index %d\n",idx);
    }
    else
    {
        printf("Collision occurred at index %d\n",idx);
    }
}
void search()
{
    printf("Enter key to search: ");
    scanf("%d",&key);

    idx = key % SIZE;

    if(table[idx] == key)
        printf("Key found at index %d\n",idx);
    else
        printf("Key not found\n");
}

void deleteKey()
{
    printf("Enter key to delete: ");
    scanf("%d",&key);

    idx = key % SIZE;

    if(table[idx] == key)
    {
        table[idx] = -1;
        printf("Key deleted\n");
    }
    else
    {
        printf("Key not found\n");
    }
}
void display()
{
    for(i=0;i<SIZE;i++)
    {
        if(table[i] == -1)
            printf("Index %d: -1\n",i);
        else
            printf("Index %d: %d\n",i,table[i]);
    }
}

int main()
{
    printf("Implementation of Division Method\n");
    for(i=0;i<SIZE;i++){
    	table[i] = -1;
	}
    while(1)
    {
        printf("\n1.Insert\n2.Search\n3.Delete\n4.Display\n5.Exit\n");
        printf("Enter choice: ");
        scanf("%d",&ch);

        switch(ch)
        {
            case 1:
                insert();
                break;

            case 2:
                search();
                break;

            case 3:
                deleteKey();
                break;

            case 4:
                display();
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }
}


//Mid Square Method
#include <stdio.h>
#define MAX 100

int table[MAX];
int size;
int count = 0;

void initialize()
{
    int i;
    for(i=0;i<size;i++)
        table[i] = -1;
}
int midSquareHash(int key)
{
    long long square = (long long)key * key;
    int mid;
    square = square / 10;     
    mid = square % 100;       
    return mid % size;        
}
void insert(int key)
{
    int index = midSquareHash(key);
    if(table[index] == -1)
    {
        table[index] = key;
        count++;
    }
    else
    {
        printf("Collision at index %d. Overwriting.\n", index);
        table[index] = key;
    }
}
int search(int key)
{
    int index = midSquareHash(key);
    if(table[index] == key)
        return index;
    else
        return -1;
}
void display()
{
    int i;
    for(i=0;i<size;i++)
    {
        if(table[i] == -1)
            printf("Index %d : Empty\n", i);
        else
            printf("Index %d : %d\n", i, table[i]);
    }
}
int main()
{
    int n,i,key,choice,result;
    printf("Mid Square Method Hashing\n");
    printf("1.Insert  2.Display  3.Search  4.Exit\n");
    printf("Enter table size: ");
    scanf("%d",&size);
    initialize();
    display();
    printf("Enter number of keys: ");
    scanf("%d",&n);
    printf("Enter keys:\n");
    for(i=0;i<n;i++)
    {
        scanf("%d",&key);
        insert(key);
    }
    do
    {
        printf("\nEnter your choice: ");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1:
                printf("Enter key to insert: ");
                scanf("%d",&key);
                insert(key);
                break;

            case 2:
                display();
                break;

            case 3:
                printf("Enter key to search: ");
                scanf("%d",&key);
                result = search(key);

                if(result != -1)
                    printf("Key found at index %d\n", result);
                else
                    printf("Key not found\n");
                break;

            case 4:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    }while(choice != 4);

    return 0;
}


//Linear Probing
#include <stdio.h>
#include <stdlib.h>
#define SIZE 10
int table[SIZE];
int key,idx,i;
int ch;
void insert()
{
    printf("Enter key: ");
    scanf("%d",&key);
    idx = key % SIZE;
    for(i=0;i<SIZE;i++)
    {
        if(table[idx] == -1)
        {
            table[idx] = key;
            printf("Inserted at index %d\n",idx);
            return;
        }
        idx = (idx + 1) % SIZE;
    }
    printf("Hash Table Full\n");
}
void search()
{
    printf("Enter key to search: ");
    scanf("%d",&key);
    idx = key % SIZE;
    for(i=0;i<SIZE;i++)
    {
        if(table[idx] == key)
        {
            printf("Key found at index %d\n",idx);
            return;
        }
        if(table[idx] == -1)
            break;
        idx = (idx + 1) % SIZE;
    }
    printf("Key not found\n");
}
void deleteKey()
{
    printf("Enter key to delete: ");
    scanf("%d",&key);
    idx = key % SIZE;
    for(i=0;i<SIZE;i++)
    {
        if(table[idx] == key)
        {
            table[idx] = -1;
            printf("Key deleted\n");
            return;
        }
        if(table[idx] == -1)
            break;
        idx = (idx + 1) % SIZE;
    }
    printf("Key not found\n");
}
void display()
{
    for(i=0;i<SIZE;i++)
    {
        if(table[i] == -1)
		{
        printf("Index %d: -1\n",i);
        }
        else{
        	printf("Index %d: %d\n",i,table[i]);
		}
    }
}
int main()
{
    printf("Implementation of Linear Probing\n");
    for(i=0;i<SIZE;i++)
	{
    	table[i] = -1;
	}        
    while(1)
    {
        printf("\n1.Insert\n2.Search\n3.Delete\n4.Display\n5.Exit\n");
        printf("Enter choice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                insert();
                break;

            case 2:
                search();
                break;
            case 3:
                deleteKey();
                break;
            case 4:
                display();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
}


//Quadratic Probing
#include <stdio.h>
#include <stdlib.h>
#define SIZE 10

int table[SIZE];
int key,idx,i,ch;

void insert()
{
    printf("Enter key: ");
    scanf("%d",&key);

    for(i=0;i<SIZE;i++)
    {
        idx = ((key % SIZE) + i*i) % SIZE;

        if(table[idx] == -1)
        {
            table[idx] = key;
            printf("Inserted at index %d\n",idx);
            return;
        }
    }
    printf("Hash Table Full\n");
}

void search()
{
    printf("Enter key to search: ");
    scanf("%d",&key);

    for(i=0;i<SIZE;i++)
    {
        idx = ((key % SIZE) + i*i) % SIZE;

        if(table[idx] == key)
        {
            printf("Key found at index %d\n",idx);
            return;
        }

        if(table[idx] == -1)
            break;
    }

    printf("Key not found\n");
}

void deleteKey()
{
    printf("Enter key to delete: ");
    scanf("%d",&key);

    for(i=0;i<SIZE;i++)
    {
        idx = ((key % SIZE) + i*i) % SIZE;

        if(table[idx] == key)
        {
            table[idx] = -1;
            printf("Key deleted\n");
            return;
        }

        if(table[idx] == -1)
            break;
    }

    printf("Key not found\n");
}

void display()
{
    for(i=0;i<SIZE;i++)
    {
        if(table[i] == -1)
            printf("Index %d: -1\n",i);
        else
            printf("Index %d: %d\n",i,table[i]);
    }
}

int main()
{
    printf("Implementation of Quadratic Probing\n");
    for(i=0;i<SIZE;i++)
	{
	table[i] = -1;
	}
    while(1)
    {
        printf("\n1.Insert\n2.Search\n3.Delete\n4.Display\n5.Exit\n");
        printf("Enter choice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                insert();
                break;
            case 2:
                search();
                break;
            case 3:
                deleteKey();
                break;
            case 4:
                display();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
}


// separate chaining
#include <stdio.h>
#include <stdlib.h>
#define SIZE 10
struct node
{
    int data;
    struct node *next;
};
struct node *table[SIZE] = {NULL};
int key,idx;
void insert()
{
    struct node *newnode = (struct node*)malloc(sizeof(struct node));
    if(newnode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }
    printf("Enter key: ");
    scanf("%d",&key);
    idx = key % SIZE;
    newnode->data = key;
    newnode->next = table[idx];
    table[idx] = newnode;
    printf("Inserted at index %d\n",idx);
}
void search()
{
    printf("Enter key to search: ");
    scanf("%d",&key);
    idx = key % SIZE;
    struct node *temp = table[idx];
    while(temp != NULL)
    {
        if(temp->data == key)
        {
            printf("Key found at index %d\n",idx);
            return;
        }
        temp = temp->next;
    }
    printf("Key not found\n");
}
void deleteKey()
{
    printf("Enter key to delete: ");
    scanf("%d",&key);
    idx = key % SIZE;
    if(table[idx] == NULL)
    {
        printf("Index empty. Key not found\n");
        return;
    }
    struct node *temp = table[idx];
    struct node *prev = NULL;
    while(temp != NULL)
    {
        if(temp->data == key)
        {
            if(prev == NULL)
                table[idx] = temp->next;
            else
                prev->next = temp->next;
            free(temp);
            printf("Key deleted\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("Key not found\n");
}
void display()
{
    int i;
    for(i=0;i<SIZE;i++)
    {
        printf("Index %d: ",i);
        struct node *temp = table[i];
        while(temp != NULL)
        {
            printf("%d -> ",temp->data);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}
int main()
{
    int i,ch;
    printf("Implementation of Separate Chaining\n");
    for(i=0;i<SIZE;i++)
	{
	table[i] = NULL;
	}
    while(1)
    {
        printf("\n1.Insert\n2.Search\n3.Delete\n4.Display\n5.Exit\n");
        printf("Enter choice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                insert();
                break;
            case 2:
                search();
                break;
            case 3:
                deleteKey();
                break;
            case 4:
                display();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
}

//Binary Tree Implementation
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left;
    struct node *right;
};
struct node *root = NULL;

struct node* createNode()
{
    int value;
    scanf("%d", &value);
    struct node* newNode = (struct node*)malloc(sizeof(struct node));
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    
    return newNode;
    
}
void createTree()
{
    printf("Enter value for Root Node:\n");
    root = createNode();

    printf("Enter value for Left Child of Root:\n");
    root->left = createNode();

    printf("Enter value for Right Child of Root:\n");
    root->right = createNode();
}
void preorder()
{
    if(root == NULL)
    {
        return;
    }

    printf("%d ", root->data);

    if(root->left != NULL)
    {
        printf("%d ", root->left->data);
    }

    if(root->right != NULL)
    {
        printf("%d ", root->right->data);
    }
}
void inorder()
{
    if(root == NULL)
    {
        return;
    }
    if(root->left != NULL)
    {
        printf("%d ", root->left->data);
    }
    printf("%d ", root->data);
    if(root->right != NULL)
    {
        printf("%d ", root->right->data);
    }
}
void postorder()
{
    if(root == NULL)
    {
        return;
    }
    if(root->left != NULL)
    {
        printf("%d ", root->left->data);
    }
    if(root->right != NULL)
    {
        printf("%d ", root->right->data);
    }
    printf("%d ", root->data);
}
int main()
{
    printf("Binary Tree Creation (Only Root, Left, Right)\n");
    createTree();

    printf("\nPreorder Traversal: ");
    preorder();

    printf("\nInorder Traversal: ");
    inorder();

    printf("\nPostorder Traversal: ");
    postorder();

    return 0;
}


// separate chaining
#include <stdio.h>
#include <stdlib.h>
#define SIZE 10
struct node
{
    int data;
    struct node *next;
};
struct node *table[SIZE] = {NULL};
int key,idx;
void insert()
{
    struct node *newnode = (struct node*)malloc(sizeof(struct node));
    if(newnode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }
    printf("Enter key: ");
    scanf("%d",&key);
    idx = key % SIZE;
    newnode->data = key;
    newnode->next = table[idx];
    table[idx] = newnode;
    printf("Inserted at index %d\n",idx);
}
void search()
{
    printf("Enter key to search: ");
    scanf("%d",&key);
    idx = key % SIZE;
    struct node *temp = table[idx];
    while(temp != NULL)
    {
        if(temp->data == key)
        {
            printf("Key found at index %d\n",idx);
            return;
        }
        temp = temp->next;
    }
    printf("Key not found\n");
}
void deleteKey()
{
    printf("Enter key to delete: ");
    scanf("%d",&key);
    idx = key % SIZE;
    if(table[idx] == NULL)
    {
        printf("Index empty. Key not found\n");
        return;
    }
    struct node *temp = table[idx];
    struct node *prev = NULL;
    while(temp != NULL)
    {
        if(temp->data == key)
        {
            if(prev == NULL)
                table[idx] = temp->next;
            else
                prev->next = temp->next;
            free(temp);
            printf("Key deleted\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("Key not found\n");
}
void display()
{
    int i;
    for(i=0;i<SIZE;i++)
    {
        printf("Index %d: ",i);
        struct node *temp = table[i];
        while(temp != NULL)
        {
            printf("%d -> ",temp->data);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}
int main()
{
    int i,ch;
    printf("Implementation of Separate Chaining\n");
    for(i=0;i<SIZE;i++)
	{
	table[i] = NULL;
	}
    while(1)
    {
        printf("\n1.Insert\n2.Search\n3.Delete\n4.Display\n5.Exit\n");
        printf("Enter choice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                insert();
                break;
            case 2:
                search();
                break;
            case 3:
                deleteKey();
                break;
            case 4:
                display();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
}



//Quadratic Probing
#include <stdio.h>
#include <stdlib.h>
#define SIZE 10

int table[SIZE];
int key,idx,i,ch;

void insert()
{
    printf("Enter key: ");
    scanf("%d",&key);

    for(i=0;i<SIZE;i++)
    {
        idx = ((key % SIZE) + i*i) % SIZE;

        if(table[idx] == -1)
        {
            table[idx] = key;
            printf("Inserted at index %d\n",idx);
            return;
        }
    }
    printf("Hash Table Full\n");
}

void search()
{
    printf("Enter key to search: ");
    scanf("%d",&key);

    for(i=0;i<SIZE;i++)
    {
        idx = ((key % SIZE) + i*i) % SIZE;

        if(table[idx] == key)
        {
            printf("Key found at index %d\n",idx);
            return;
        }

        if(table[idx] == -1)
            break;
    }

    printf("Key not found\n");
}

void deleteKey()
{
    printf("Enter key to delete: ");
    scanf("%d",&key);

    for(i=0;i<SIZE;i++)
    {
        idx = ((key % SIZE) + i*i) % SIZE;

        if(table[idx] == key)
        {
            table[idx] = -1;
            printf("Key deleted\n");
            return;
        }

        if(table[idx] == -1)
            break;
    }

    printf("Key not found\n");
}

void display()
{
    for(i=0;i<SIZE;i++)
    {
        if(table[i] == -1)
            printf("Index %d: -1\n",i);
        else
            printf("Index %d: %d\n",i,table[i]);
    }
}

int main()
{
    printf("Implementation of Quadratic Probing\n");
    for(i=0;i<SIZE;i++)
	{
	table[i] = -1;
	}
    while(1)
    {
        printf("\n1.Insert\n2.Search\n3.Delete\n4.Display\n5.Exit\n");
        printf("Enter choice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                insert();
                break;
            case 2:
                search();
                break;
            case 3:
                deleteKey();
                break;
            case 4:
                display();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
}