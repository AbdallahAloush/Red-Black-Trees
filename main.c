#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

typedef struct node
{
    char* word;
    int color;                  //1--> red      0--> black
    struct node* parent;
    struct node* left;
    struct node* right;
} node;

int size = 0;
node* root = NULL;

node* newNode (char* input)
{
    node* newNode = (node*)malloc(sizeof(node));
    newNode->word = (char*)malloc(strlen(input) + 1);
    strcpy(newNode->word, input);
    newNode->parent = NULL;
    newNode->left  = NULL;
    newNode->right = NULL;
    newNode->color = 1;                 // 1 Means red Node
    return newNode;
}

node* insert (node* x, node* temp)                  //Ordinary BST insertion function
{
    if (x == NULL)
        x = temp;

    else if(strcasecmp(temp->word, x->word) < 0)
    {
        x->left = insert(x->left, temp);
        x->left->parent = x;
    }
    else if(strcasecmp(temp->word, x->word) > 0)
    {
        x->right = insert(x->right, temp);
        x->right->parent = x;
    }
    return x;
}

void rightrotate(node* temp)
{
    node* left = temp->left;
    temp->left = left->right;
    if (temp->left)
        temp->left->parent = temp;
    left->parent = temp->parent;
    if (!temp->parent)
        root = left;
    else if (temp == temp->parent->left)
        temp->parent->left = left;
    else
        temp->parent->right = left;
    left->right = temp;
    temp->parent = left;
}

void leftrotate(node* temp)
{
    node* right = temp->right;
    temp->right = right->left;
    if (temp->right)
        temp->right->parent = temp;
    right->parent = temp->parent;
    if (!temp->parent)
        root = right;
    else if (temp == temp->parent->left)
        temp->parent->left = right;
    else
        temp->parent->right = right;
    right->left = temp;
    temp->parent = right;
}

void fixup(node* x, node* temp)
{
    node* parent = NULL;
    node* grandParent = NULL;

    while ((temp != x) && (temp->color != 0) && (temp->parent->color == 1))
    {
        parent = temp->parent;
        grandParent = temp->parent->parent;
        if (parent == grandParent->left)
        {

            node* uncle = grandParent->right;
            if (uncle != NULL && uncle->color == 1)
            {
                grandParent->color = 1;
                parent->color = 0;
                uncle->color = 0;
                temp = grandParent;
            }

            else
            {
                if (temp == parent->right)
                {
                    leftrotate(parent);
                    temp = parent;
                    parent = temp->parent;
                }
                rightrotate(grandParent);
                int t = parent->color;
                parent->color = grandParent->color;
                grandParent->color = t;
                temp= parent;
            }
        }
        else
        {
            struct node* uncle = grandParent->left;
            if ((uncle != NULL) && (uncle->color == 1))
            {
                grandParent->color = 1;
                parent->color = 0;
                uncle->color = 0;
                temp = grandParent;
            }
            else
            {
                if (temp == parent->left)
                {
                    rightrotate(parent);
                    temp = parent;
                    parent = temp->parent;
                }
                leftrotate(grandParent);
                int t = parent->color;
                parent->color = grandParent->color;
                grandParent->color = t;
                temp = parent;
            }
        }
    }
    root->color = 0;
}

void inorder(node* temp)
{
    if (temp == NULL)
        return;
    inorder(temp->left);
    printf("%s\n", temp->word);
    inorder(temp->right);
}

node* loadAndCreateTree ()
{
    char temp[260];
    FILE* dictionary;
    dictionary = fopen("EN-US-Dictionary.txt", "r");
    if (dictionary == NULL)
        printf("The file is not found!!");
    else
    {
        while (!feof(dictionary))
        {
            fscanf(dictionary, "%[^\n]\n", temp);
            node* nNode = newNode(temp);
            root = insert(root, nNode);
            fixup (root, nNode);
            size++;
        }
    }
    fclose(dictionary);
    return root;
}

int search(char* input)
{
    int flag=0;
    node* temp = root;

    while(temp!=NULL && flag==0)
    {
        if(strcasecmp(input,temp->word)>0)
            temp=temp->right;
        else if(strcasecmp(input,temp->word)<0)
            temp=temp->left;
        else if(strcasecmp(input,temp->word)==0)
        {
            flag=1;
        }
    }
    return flag;
}

int max(int x, int y)
{
    if (x>y)
        return x;
    else
        return y;
}

int findHeight(node* x)
{
    if (x == NULL)
        return -1;
    return max(findHeight(x->left), findHeight(x->right)) + 1;
}

node* manualInsertion(node* root)
{
    char input[100];
    printf("\nEnter a word to be inserted:\t");
    scanf("%s",input);
    node* temp = newNode(input);
    if(search(input)==0)
    {
        insert(root, temp);
        size++;
        fixup(root, temp);
        printf("\nInserted\nsize after insertion: %d\nheight after insertion: %d\n\n",size, findHeight(root));
    }
    else
        printf("already in the tree");

    return root;
}

void menu(node* root)
{
    int o;
    printf("\n\nChoose what you want to do:\n");
    printf("1--> Print the dictionary in order.\n");
    printf("2--> search for a word in the dictionary.\n");
    printf("3--> Insert a new word into the dictionary.\n");
    printf("4--> height of the tree.\n");
    printf("5--> size of the tree.\n");
    printf("6--> close.\n");
    scanf("%d", &o);
    char w[200];
    switch (o)
    {
    case 1:
        inorder(root);
        break;
    case 2:
        printf("\nEnter the word you want to look up in the dictionary:\t");
        scanf("%s",w);
        int f = search(w);
        if (f == 1)
            printf("%s was found in the dictionary.\n", w);
        else
            printf("%s was not found in the dictionary.\n\a\a",w);
        break;
    case 3:
        manualInsertion(root);
        break;
    case 4:
        printf("The height of the tree is: %d", findHeight(root));
        break;
    case 5:
        printf("The size of the tree is: %d", size);
        break;
    case 6:
        exit(0);
    default:
        printf("An Error occurred\a\a");
    }
    return menu(root);
}


int main()
{
    root = loadAndCreateTree();
    menu(root);
    return 0;
}


