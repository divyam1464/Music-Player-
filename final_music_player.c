#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_SONGS 2

struct Songtree {
    char title1[100];
    char singer1[100];
    struct Songtree* left;
    struct Songtree* right;
};
struct Songtree* createSong(char title1[], char singer1[]) {
    struct Songtree* newNode = (struct Songtree*)malloc(sizeof(struct Songtree));
    strcpy(newNode->title1, title1);
    strcpy(newNode->singer1, singer1);
    newNode->left = newNode->right = NULL;
    return newNode;
}
struct Songtree* insertSong(struct Songtree* root, char title1[], char singer1[]) {
    if (root == NULL) {
        return createSong(title1, singer1);
    }
    
    int cmp = strcmp(singer1, root->singer1);
    
    if (cmp < 0) {
        root->left = insertSong(root->left, title1, singer1);
    } else if (cmp > 0) {
        root->right = insertSong(root->right, title1, singer1);
    } else {
        root->left = insertSong(root->left, title1, singer1);
    }
    
    return root;
}
void listSongsBySinger(struct Songtree* root, char singer1[]) {
    if (root == NULL) {
        return;
    }
    
    listSongsBySinger(root->left, singer1);
    
    if (strcmp(root->singer1, singer1) == 0) {
        printf("Song: %s, Singer: %s\n", root->title1, root->singer1);
    }
    
    listSongsBySinger(root->right, singer1);
}

typedef struct {
    char title[100];
    char singer[100];
} Song;

typedef struct {
    Song songs[MAX_SONGS];
    int top;
} SongStack;


void initializeStack(SongStack *stack) {
    stack->top = -1;
}

int isEmpty(SongStack *stack) {
    return stack->top == -1;
}

void push(SongStack *stack, Song song) {
    if (stack->top < MAX_SONGS - 1) {
        stack->top++;
        stack->songs[stack->top] = song;
    } else {
        for (int i = 0; i < MAX_SONGS - 1; i++) {
            stack->songs[i] = stack->songs[i + 1];
        }
        stack->songs[MAX_SONGS - 1] = song;
    }
}

void displayRecentSongs(SongStack *stack) {
    printf("Recent Songs:\n");
    for (int i = stack->top; i >= 0; i--) {
        printf("%d. %s by %s\n", stack->top - i + 1, stack->songs[i].title,stack->songs[i].singer);
    }
    printf("\n");
}

struct node{
    char data[40];
    char data1[40];
    struct node*next;
    struct node*prev;
};

typedef struct Songq {
    char title[100];
    int rating;
    struct Songq* next;
} Songq;

typedef struct QueueNode {
    Songq* songq;
    struct QueueNode* next;
} QueueNode;


typedef struct Queue {
    QueueNode* front;
    QueueNode* rear;
} Queue;

Songq* createSongq(const char* title) {
    Songq* newSong = (Songq*)malloc(sizeof(Songq));
    strcpy(newSong->title, title);
    newSong->rating = 0;
    newSong->next = NULL;
    return newSong;
}


void addSong(Songq** head, const char* title) {
    Songq* newSong = createSongq(title);
    newSong->next = *head;
    *head = newSong;
}

void displaySongs(Songq* head) {
    Songq* current = head;
    while (current != NULL) {
        printf("Song: %s, Rating: %d\n", current->title, current->rating);
        current = current->next;
    }
}

void voteForSong(Songq* songq) {
    songq->rating += 1;
}

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->front = queue->rear = NULL;
    return queue;
}

void enqueue(Queue* queue, Songq* songq) {
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    newNode->songq = songq;
    newNode->next = NULL;

    if (queue->rear == NULL) {
        queue->front = queue->rear = newNode;
    } else {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
}

void displayQueue(Queue* queue) {
    QueueNode* current = queue->front;
    Songq* songArray[100]; 
    int index = 0;
    printf("Queue:\n");
    while (current != NULL) {
        songArray[index] = current->songq;
        current = current->next;
        index++;
    }

    for (int i = 0; i < index - 1; i++) {
        for (int j = i + 1; j < index; j++) {
            if (songArray[i]->rating < songArray[j]->rating) {
                Songq* temp = songArray[i];
                songArray[i] = songArray[j];
                songArray[j] = temp;
            }
        }
    }
    for (int i = 0; i < index; i++) {
        printf("Title: %s, Rating: %d\n", songArray[i]->title, songArray[i]->rating);
    }
}

char temp[40];
char temp1[40];
struct node*head=NULL;
struct node*current_node=NULL;

void insert(){
     struct Songtree* root = NULL;
    printf("Enter Music Name : ");
    while((getchar())!='\n');
    scanf("%[^\n]%*c",temp);
    printf("Enter Singer Name : ");
    scanf("%[^\n]%*c",temp1);

    struct node* new_node=(struct node*)malloc(sizeof(struct node));
    strcpy(new_node->data,temp);
    strcpy(new_node->data1,temp1);
    if(head==NULL){
        new_node->next=new_node->prev=new_node;
        head=current_node=new_node;
        return;
    }
    struct node*last=head->prev;
    new_node->prev=last;
    last->next=new_node;
    new_node->next=head;
    head->prev=new_node;
}

void Delete_element() {
    if (head == NULL) {
        printf("No Music is there to delete!\n");
        return;
    }
    printf("Enter Music Name to delete:\n");
    while ((getchar()) != '\n');
    scanf("%[^\n]%*c", temp);
    printf("\n");

    struct node *ptr = head;
    struct node *prev = NULL; 

    do {
        if (strcmp(ptr->data, temp) == 0) {
            printf("Music deleted!\n");
            if (current_node == ptr) {
                current_node = ptr->next;
            }

            if (ptr->next == ptr) 
            { 
                head = NULL;
                free(ptr);
                return;
            }

            if (prev) {
                prev->next = ptr->next;
            }

            if (head == ptr) {
                head = ptr->next;
            }

            free(ptr);
            return;
        }
        prev = ptr;
        ptr = ptr->next;
    } while (ptr != head);

    printf("No Music file is there with this name!\n");
}

void show(){
    if(head==NULL){
        printf("Playlist is Empty!\n");
        return;
    }
    struct node*show_ptr=head;
    printf("\n");
    int i=1;
    printf("Displaying Playlist :\n");
    do{
        printf("Song %d : %s by %s\n",i,show_ptr->data,show_ptr->data1);
        i++;
        show_ptr=show_ptr->next;
    }while(show_ptr!=head);
}

void next_node(){
    if(current_node==NULL){
        printf("No songs in Playlist!\n");
    }
    else{
        current_node=current_node->next;
        printf("Playing Next Song : %s by %s\n",current_node->data,current_node->data1);
    }
}

void prev_node(){
    if(current_node==NULL){
        printf("No songs in Playlist!\n");
    }
    else{
        current_node=current_node->prev;
        printf("Playing Previous Song : %s by %s\n",current_node->data,current_node->data1);
    }
}

void first_node(){
    if(head==NULL){
        printf("Playlist is Empty!\n");
    }
    else{
        printf("Playing First Music : %s by %s\n",head->data,head->data1);
    }
}

void last_node(){
    if(head==NULL){
        printf("Playlist is Empty!\n");
    }
    else{
        printf("Playing Last Music : %s by %s\n",head->prev->data,head->prev->data1);
    }
}

void specific_data(){
    if(head==NULL){
        printf("No music is there to be searched!\n");
        return;
    }
     struct node*ptr=head;
    printf("Enter Music Name to search:\n");
    while((getchar())!='\n');
    scanf("%[^\n]%*c",temp);
    printf("\n");
    do{
        if(strcmp(head->data,temp)==0){
            printf("Music Found!\n");
            printf("Playing Music : %s by %s\n",head->data,head->data1);
            return;
        }
        head=head->next;
    }while(head->next!=NULL);
    printf("There is no Music file with this name!\n");
}

int main(){
    Songq* songList = NULL;
    struct Songtree* root = NULL;
    char singerToFind[100];
    SongStack recentSongs;
    initializeStack(&recentSongs);

    int choice;
     char title[100], singer[100];
     
    menu:
    printf("--------------------------------------\n");
    printf("|             Music Player           |\n");
    printf("--------------------------------------\n");
    printf("1. Add Music\n");
    printf("2. Remove Music\n");
    printf("3. Show Playlist\n");
    printf("4. Play next file\n");
    printf("5. Play previous file,\n");
    printf("6. Play first file\n");
    printf("7. Play Last file\n");
    printf("8. Play specific file.\n");
    printf("9. Display recent 2 songs.\n");
    printf("10. You want songs of a particular singer.\n");
    printf("11. Favourites\n");
    printf("12. Exit\n\n");
     printf("Enter Choice : ");
    scanf("%d",&choice);

    if (choice == 1)
       {
           insert();
           strcpy(title,temp);
           strcpy(singer,temp1);
           Song newSong;
           strcpy(newSong.title, title);
           strcpy(newSong.singer, singer);
           push(&recentSongs, newSong);
           printf("Song added to the playlist.\n");
           root=insertSong(root,temp,temp1);
           addSong(&songList, temp);
       }

    else if (choice == 2)
        Delete_element();

    else if (choice == 3)
        show();

    else if (choice == 4)
    {
        next_node();
         Song newSong;
         strcpy(newSong.title, current_node->data);
          strcpy(newSong.singer, current_node->data1);
         push(&recentSongs, newSong);
    }

    else if (choice == 5)
       {
           prev_node();
            Song newSong;
         strcpy(newSong.title, current_node->data);
         strcpy(newSong.singer, current_node->data1);
         push(&recentSongs, newSong);
       }

    else if (choice == 6)
       {
           first_node();
            Song newSong;
         strcpy(newSong.title, head->data);
         strcpy(newSong.singer, head->data1);
         push(&recentSongs, newSong);
       }

    else if (choice == 7)
        {
            last_node();
             Song newSong;
         strcpy(newSong.title, head->prev->data);
          strcpy(newSong.singer, head->prev->data1);
         push(&recentSongs, newSong);
        }

    else if (choice == 8)
        {
          specific_data();
           Song newSong;
         strcpy(newSong.title, head->data);
         strcpy(newSong.singer, head->data1);
         push(&recentSongs, newSong);
        }
        else if (choice == 9)
         displayRecentSongs(&recentSongs);
         else if(choice==10)
         {
             printf("Enter Artist whose playlist you want : ");
              while((getchar())!='\n');
             scanf("%[^\n]%*c",singerToFind);
              printf("Songs by Singer: %s\n", singerToFind);
           listSongsBySinger(root, singerToFind);
         }
     else if(choice==11)
    {
        printf("Vote for your favourite song !!");
    for (int i = 0; i < 3; i++) 
    {
        Songq* current = songList;
        while (current != NULL) 
        {
            printf("User %d, vote for %s: ", i + 1, current->title);
            int rating;
            scanf("%d", &rating);
            current->rating += rating;
            current = current->next;
         }
        
     }
   
    Queue* queue = createQueue();
    Songq* current = songList;
    while (current != NULL) {
        if (current->rating > 10) {
            enqueue(queue, current);
        }
        current = current->next;
    }

    displayQueue(queue);
    }
    else
        exit(0);

        goto menu;
return 0;
}