#include <stdio.h>    // For printf()
#include <stdlib.h>   // For malloc() and free()
#include <string.h>   // For strcpy(), strcmp()

// -----------------------------
// STRUCTURE DEFINITION
// -----------------------------
struct Song {
    char title[50];        // Title of the song
    struct Song* next;     // Pointer to the next song (node)
};

// -----------------------------
// ADD A SONG TO PLAYLIST
// -----------------------------
void addSong(struct Song** head_ref, const char* title) {

    struct Song* newSong = (struct Song*)malloc(sizeof(struct Song));
    if(newSong == NULL){
        printf("Out of memory.\n");
        return;
    }
    strcpy(newSong->title, title);

    //Case 1 : Empty playlist
    if(*head_ref == NULL){
        newSong->next = newSong;
        *head_ref = newSong;
        return;
    }

    //Case 2 : Non-empty playlist
    struct Song* temp = *head_ref;
    while(temp->next != *head_ref){
        temp = temp->next;
    }
    temp->next = newSong;
    newSong->next = *head_ref;
}

// -----------------------------
// COUNT SONGS IN THE CIRCULAR LINKED LIST
// -----------------------------
int countSongs(struct Song* head) {

    if (head == NULL){
        return 0;
    }

    struct Song* temp = head; 
    int count = 0;

    //we could use a while loop as well but since the pdf wants it in do-while form, let's use that one
    do{
        count++;
        temp = temp->next;
    } while (temp != head);
    
    return count;
}

// -----------------------------
// DELETE A SONG BY TITLE
// -----------------------------
void deleteSong(struct Song** head_ref, const char* songName) {

    //Case 1 : Playlist is empty
    if (*head_ref == NULL) {
        printf("Playlist is empty, nothing to delete.\n");
        return;
    }

    struct Song* theSongToBeDeleted = *head_ref;
    struct Song* temp = *head_ref;

    //Case 2 : Deleting the head song
    //firstly, I'm checking if the item I want to delete is already the head
    if(strcmp(theSongToBeDeleted->title, songName) == 0){
        while(temp->next != *head_ref){
            temp = temp->next;
        }
        temp->next = theSongToBeDeleted->next;
        *head_ref = temp->next;
        //so I can print an output that shows that I've deleted the head
        printf("Deleted head song : %s\n", songName);
        free(theSongToBeDeleted);
    }else{
    //Case 3 : Deleting a middle song AND Case 4 : Deleting the last song
    //these cases basically share the same logic so I've combined them
        while(strcmp(theSongToBeDeleted->title, songName) != 0){
            temp = theSongToBeDeleted;
            theSongToBeDeleted = theSongToBeDeleted->next;
    //Case 5 : Attempting to delete a song that does not exist
            //in order to avoid the infinite loop that is created in here when a song that doesn't exist is typed we need this if block
            if(strcmp(theSongToBeDeleted->title, (*head_ref)->title) == 0){
                printf("%s is not found in the playlist!!!\n\n", songName);
                return;
            }
        }
        temp->next = theSongToBeDeleted->next;
        if(temp->next == *head_ref){
            //since it's a circular linked list, temp's next pointing the head means that temp is the last item
            printf("Deleted last song : %s\n", songName);
            free(theSongToBeDeleted);
        }else{
            //otherwise, it's not the last item
            printf("Deleted song : %s\n", songName);
            free(theSongToBeDeleted);
        }
    }
}

// -----------------------------
// PRINT PLAYLIST (CIRCULAR LINKED LIST)
// -----------------------------
void printPlaylist(struct Song* start) {

    //if the playlist is empty
    if (start == NULL) {
        printf("Playlist is empty.\n");
        return;
    }
    
    struct Song* temp = start;
    
    do {
        printf("%s -> ", temp->title);
        temp = temp->next;
    } while (temp != start);
    printf("(back to %s)\n", start->title);
    printf("\n");
}

// -----------------------------
// REVERSE PLAYLIST
// -----------------------------
void reversePlaylist(struct Song** head_ref) {

    //if the playlist is empty or has only one single element, there is no point in reversing it
    if (*head_ref == NULL || (*head_ref)->next == *head_ref){
        return;
    }

    struct Song* current = *head_ref;
    struct Song* nextNode = NULL;
    struct Song* prevNode = NULL;

    do {
        nextNode = current->next; //keeping the next song
        current->next = prevNode; //reversing (pointing to the previous song)
        prevNode = current; //moving prevNode a step forward
        current = nextNode; //moving current a step forward
    } while (current != (*head_ref));

    //the old head is now the last song so I connect it to the new head which is prevNode
    (*head_ref)->next = prevNode;
    *head_ref = prevNode;
}

// -----------------------------
// FREE PLAYLIST (CIRCULAR LINKED LIST)
// -----------------------------
void freePlaylist(struct Song* head) {
    
    //if the playlist is empty
    if(head == NULL){
        return;
    }

    struct Song* current = head->next;
    struct Song* temp;

    while(current != head){
        temp = current;
        current = current->next;
        free(temp);
    }
    free(head);
}


// -----------------------------
// MAIN FUNCTION
// -----------------------------
int main() {
    struct Song* playlist = NULL;
    int choice;
    char title[50];

    while(1){
        printf("***** PLAYLIST MANAGER *****\n");
        printf("1. Add song\n");
        printf("2. Delete song\n");
        printf("3. Print playlist\n");
        printf("4. Reverse playlist\n");
        printf("5. Count songs\n");
        printf("6. Exit\n");

        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); //cleaning the buffer

        switch(choice){
            case 1:
                printf("Enter song title (single word): ");
                scanf("%s", title);
                addSong(&playlist, title);
                break;
            case 2:
                printf("Enter song title to delete: ");
                scanf("%s", title);
                deleteSong(&playlist, title);
                break;
            case 3:
                printPlaylist(playlist);
                break;
            case 4:
                reversePlaylist(&playlist);
                printf("Playlist reversed.\n");
                break;
            case 5:
                printf("Total songs: %d\n", countSongs(playlist));
                break;
            case 6:
                freePlaylist(playlist);
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
        printf("\n");
    }
}
