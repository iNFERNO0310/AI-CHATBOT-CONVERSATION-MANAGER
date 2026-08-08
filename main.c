
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define HASH_SIZE 10

struct Chat
{
    int chatID;
    int occupied;
};

struct Chat hashTable[HASH_SIZE];

int hashFunction(int key)
{
    return key % HASH_SIZE;
}

void hash_insert()
{
    int chatID;

    printf("Enter Chat ID: ");
    scanf("%d", &chatID);

    int index = hashFunction(chatID);
    int start = index;

    while (hashTable[index].occupied)
    {
        index = (index + 1) % HASH_SIZE;

        if (index == start)
        {
            printf("Hash Table is Full!\n");
            return;
        }
    }

    hashTable[index].chatID = chatID;
    hashTable[index].occupied = 1;

    printf("Chat ID inserted successfully.\n");
}

void hash_search()
{
    int chatID;

    printf("Enter Chat ID to Search: ");
    scanf("%d", &chatID);

    int index = hashFunction(chatID);
    int start = index;

    while (hashTable[index].occupied)
    {
        if (hashTable[index].chatID == chatID)
        {
            printf("Chat ID Found at Index %d\n", index);
            return;
        }

        index = (index + 1) % HASH_SIZE;

        if (index == start)
            break;
    }

    printf("Chat ID Not Found!\n");
}

void hash_display()
{
    printf("\n HASH TABLE \n");

    for (int i = 0; i < HASH_SIZE; i++)
    {
        if (hashTable[i].occupied)
            printf("Index %d --> Chat ID %d\n", i, hashTable[i].chatID);
        else
            printf("Index %d --> EMPTY\n", i);
    }
}

void hashingMenu()
{
    int choice;

    while (1)
    {
        printf(" AI CHATBOT CHAT ID LOOKUP\n\n");
        printf("1. Insert Chat ID\n");
        printf("2. Search Chat ID\n");
        printf("3. Display Hash Table\n");
        printf("4. Back to Main Menu\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1: hash_insert();  break;
            case 2: hash_search();  break;
            case 3: hash_display(); break;
            case 4: return;
            default: printf("Invalid Choice!\n");
        }
    }
}

/* ---------------------- GRAPH (Conversation Flow) -------- */
#define GRAPH_MAX 5

int graph[GRAPH_MAX][GRAPH_MAX];
int visited[GRAPH_MAX];

char *intent[GRAPH_MAX] =
{
    "Greeting",
    "Order",
    "Support",
    "Payment",
    "Feedback"
};

void addEdge(int src, int dest)
{
    graph[src][dest] = 1;
    graph[dest][src] = 1;
}

void DFS(int vertex)
{
    visited[vertex] = 1;
    printf("%s -> ", intent[vertex]);

    for (int i = 0; i < GRAPH_MAX; i++)
    {
        if (graph[vertex][i] == 1 && !visited[i])
        {
            DFS(i);
        }
    }
}

void BFS(int start)
{
    int queueArr[GRAPH_MAX];
    int front = 0;
    int rear = 0;

    for (int i = 0; i < GRAPH_MAX; i++)
        visited[i] = 0;

    queueArr[rear++] = start;
    visited[start] = 1;

    while (front < rear)
    {
        int current = queueArr[front++];

        printf("%s -> ", intent[current]);

        for (int i = 0; i < GRAPH_MAX; i++)
        {
            if (graph[current][i] == 1 && !visited[i])
            {
                visited[i] = 1;
                queueArr[rear++] = i;
            }
        }
    }
}

void graphMenu()
{
    /* Build conversation flow once */
    static int built = 0;
    if (!built)
    {
        addEdge(0, 1); // Greeting -> Order
        addEdge(0, 2); // Greeting -> Support
        addEdge(1, 3); // Order -> Payment
        addEdge(2, 3); // Support -> Payment
        addEdge(3, 4); // Payment -> Feedback
        built = 1;
    }

    int choice;

    while (1)
    {

        printf(" AI CHATBOT CONVERSATION FLOW\n");

        printf("1. Display DFS\n");
        printf("2. Display BFS\n");
        printf("3. Back to Main Menu\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                for (int i = 0; i < GRAPH_MAX; i++)
                    visited[i] = 0;

                printf("\nDFS Traversal:\n");
                DFS(0);
                printf("END\n");
                break;

            case 2:
                printf("\nBFS Traversal:\n");
                BFS(0);
                printf("END\n");
                break;

            case 3:
                return;

            default:
                printf("Invalid Choice!\n");
        }
    }
}

/* ---------------------- LINKED LIST (User Management) ---- */
struct User
{
    int id;
    char name[50];
    struct User *next;
};

struct User *head = NULL;

void addUser()
{
    struct User *newNode, *temp;

    newNode = (struct User *)malloc(sizeof(struct User));

    printf("Enter User ID: ");
    scanf("%d", &newNode->id);

    printf("Enter User Name: ");
    getchar();
    fgets(newNode->name, 50, stdin);
    newNode->name[strcspn(newNode->name, "\n")] = '\0';

    newNode->next = NULL;

    if (head == NULL)
    {
        head = newNode;
    }
    else
    {
        temp = head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    printf("User Added Successfully!\n");
}

void deleteUser()
{
    int id;

    printf("Enter User ID to Delete: ");
    scanf("%d", &id);

    struct User *temp = head;
    struct User *prev = NULL;

    while (temp != NULL && temp->id != id)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("User Not Found!\n");
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);

    printf("User Deleted Successfully!\n");
}

void searchUser()
{
    int id;

    printf("Enter User ID: ");
    scanf("%d", &id);

    struct User *temp = head;

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            printf("\nUser Found!\n");
            printf("ID   : %d\n", temp->id);
            printf("Name : %s\n", temp->name);
            return;
        }

        temp = temp->next;
    }

    printf("User Not Found!\n");
}

void displayUsers()
{
    struct User *temp = head;

    if (head == NULL)
    {
        printf("\nNo Users Available.\n");
        return;
    }

    printf("\n USER LIST \n");

    while (temp != NULL)
    {
        printf("ID : %d\n", temp->id);
        printf("Name : %s\n", temp->name);
        printf("-------------------------\n");

        temp = temp->next;
    }
}

void linkedListMenu()
{
    int choice;

    while (1)
    {

        printf(" AI CHATBOT USER MANAGEMENT\n");

        printf("1. Add User\n");
        printf("2. Delete User\n");
        printf("3. Search User\n");
        printf("4. Display Users\n");
        printf("5. Back to Main Menu\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1: addUser();      break;
            case 2: deleteUser();   break;
            case 3: searchUser();   break;
            case 4: displayUsers(); break;
            case 5: return;
            default: printf("Invalid Choice!\n");
        }
    }
}

/* ----------------------  CIRCULAR QUEUE (Recent History) -- */
#define CQ_MAX 5
#define CQ_SIZE 100

char chat[CQ_MAX][CQ_SIZE];
int cq_front = -1;
int cq_rear = -1;
int cq_count = 0;

void recent_insert()
{
    char message[CQ_SIZE];

    printf("Enter Conversation: ");
    getchar();
    fgets(message, CQ_SIZE, stdin);
    message[strcspn(message, "\n")] = '\0';

    if (cq_front == -1)
    {
        cq_front = cq_rear = 0;
        strcpy(chat[cq_rear], message);
        cq_count++;
        printf("Conversation Saved!\n");
        return;
    }

    if (cq_count == CQ_MAX)
    {
        cq_front = (cq_front + 1) % CQ_MAX;
    }
    else
    {
        cq_count++;
    }

    cq_rear = (cq_rear + 1) % CQ_MAX;
    strcpy(chat[cq_rear], message);

    printf("Conversation Saved!\n");
}

void recent_display()
{
    if (cq_front == -1)
    {
        printf("\nNo Conversations Available.\n");
        return;
    }

    printf("\n Recent Conversations \n");

    int i = cq_front;

    for (int c = 1; c <= cq_count; c++)
    {
        printf("%d. %s\n", c, chat[i]);
        i = (i + 1) % CQ_MAX;
    }
}

void recent_latest()
{
    if (cq_front == -1)
    {
        printf("\nNo Conversations Available.\n");
        return;
    }

    printf("\nLatest Conversation:\n%s\n", chat[cq_rear]);
}

void circularQueueMenu()
{
    int choice;

    while (1)
    {

        printf(" RECENT CHAT HISTORY\n");

        printf("1. Add Conversation\n");
        printf("2. View Recent Conversations\n");
        printf("3. View Latest Conversation\n");
        printf("4. Back to Main Menu\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1: recent_insert();  break;
            case 2: recent_display(); break;
            case 3: recent_latest();  break;
            case 4: return;
            default: printf("Invalid Choice!\n");
        }
    }
}

/* ----------------------  QUEUE (Pending Messages) --------- */
#define Q_MAX 10
#define Q_SIZE 100

char msgQueue[Q_MAX][Q_SIZE];
int q_front = -1, q_rear = -1;

void queue_enqueue()
{
    if (q_rear == Q_MAX - 1)
    {
        printf("\nQueue Overflow! Cannot add more messages.\n");
        return;
    }

    if (q_front == -1)
        q_front = 0;

    q_rear++;

    printf("Enter User Message: ");
    getchar();
    fgets(msgQueue[q_rear], Q_SIZE, stdin);

    msgQueue[q_rear][strcspn(msgQueue[q_rear], "\n")] = '\0';

    printf("Message added successfully!\n");
}

void queue_dequeue()
{
    if (q_front == -1 || q_front > q_rear)
    {
        printf("\nQueue Underflow! No pending messages.\n");
        return;
    }

    printf("\nProcessing Message: %s\n", msgQueue[q_front]);
    q_front++;

    if (q_front > q_rear)
    {
        q_front = q_rear = -1;
    }
}

void queue_display()
{
    if (q_front == -1)
    {
        printf("\nNo Pending Messages.\n");
        return;
    }

    printf("\n Pending User Messages \n");

    for (int i = q_front; i <= q_rear; i++)
    {
        printf("%d. %s\n", i - q_front + 1, msgQueue[i]);
    }
}

void queue_peek()
{
    if (q_front == -1)
    {
        printf("\nQueue is Empty.\n");
        return;
    }

    printf("\nNext Message: %s\n", msgQueue[q_front]);
}

void queueMenu()
{
    int choice;

    while (1)
    {

        printf(" AI CHATBOT MESSAGE QUEUE\n");
       ;
        printf("1. Add User Message\n");
        printf("2. Process Next Message\n");
        printf("3. View Pending Messages\n");
        printf("4. Peek Next Message\n");
        printf("5. Back to Main Menu\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1: queue_enqueue(); break;
            case 2: queue_dequeue(); break;
            case 3: queue_display(); break;
            case 4: queue_peek();    break;
            case 5: return;
            default: printf("Invalid Choice!\n");
        }
    }
}

/* ---------- STACK (Conversation Context) ----- */

#define STACK_MAX 20

char contextStack[STACK_MAX][30];
int top = -1;

int isStackFull()
{
    return top == STACK_MAX - 1;
}

int isStackEmpty()
{
    return top == -1;
}

void pushContext(const char *topic)
{
    if (isStackFull())
    {
        printf("Context Stack is Full! Oldest context not tracked.\n");
        return;
    }

    top++;
    strncpy(contextStack[top], topic, 29);
    contextStack[top][29] = '\0';
}

void popContext()
{
    if (isStackEmpty())
    {
        printf("No Conversation Context to go back to!\n");
        return;
    }

    printf("Leaving Topic: %s\n", contextStack[top]);
    top--;

    if (isStackEmpty())
        printf("You are back at the start of the conversation.\n");
    else
        printf("Back to Previous Topic: %s\n", contextStack[top]);
}

void peekContext()
{
    if (isStackEmpty())
    {
        printf("No Active Topic.\n");
        return;
    }

    printf("Current Topic: %s\n", contextStack[top]);
}

void displayStack()
{
    if (isStackEmpty())
    {
        printf("\nContext Stack is Empty.\n");
        return;
    }

    printf("\n Conversation Context (Most Recent First) \n");

    for (int i = top; i >= 0; i--)
    {
        printf("%d. %s\n", top - i + 1, contextStack[i]);
    }
}

void stackMenu()
{
    int choice;
    char topic[30];

    while (1)
    {

        printf(" CONVERSATION CONTEXT (STACK)\n");

        printf("1. Push Topic Manually\n");
        printf("2. Go Back / Undo Last Topic\n");
        printf("3. View Current Topic\n");
        printf("4. Display Context Stack\n");
        printf("5. Back to Main Menu\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice)
        {
            case 1:
                printf("Enter Topic Name: ");
                fgets(topic, sizeof(topic), stdin);
                topic[strcspn(topic, "\n")] = '\0';
                pushContext(topic);
                break;

            case 2: popContext();    break;
            case 3: peekContext();   break;
            case 4: displayStack();  break;
            case 5: return;
            default: printf("Invalid Choice!\n");
        }
    }
}

/* ---------------------- MODULE 7: TALK TO AI (Chat Engine) --------- */



int nextChatID = 1000; /* auto-incrementing Chat ID for the hash table */

/* Very simple rule-based intent detector + reply generator */
const char *getAIResponse(const char *msg, int *intentIndex)
{
    if (strstr(msg, "hi") || strstr(msg, "hello") || strstr(msg, "hey"))
    {
        *intentIndex = 0; /* Greeting */
        return "Hello! How can I help you today?";
    }
    else if (strstr(msg, "order"))
    {
        *intentIndex = 1; /* Order */
        return "Sure, I can help you place or track an order.";
    }
    else if (strstr(msg, "help") || strstr(msg, "support") || strstr(msg, "issue") || strstr(msg, "problem"))
    {
        *intentIndex = 2; /* Support */
        return "I'm sorry you're facing an issue. Let me connect you to support.";
    }
    else if (strstr(msg, "pay") || strstr(msg, "payment") || strstr(msg, "bill"))
    {
        *intentIndex = 3; /* Payment */
        return "You can complete your payment securely. Do you need the payment link?";
    }
    else if (strstr(msg, "feedback") || strstr(msg, "review") || strstr(msg, "rating"))
    {
        *intentIndex = 4; /* Feedback */
        return "Thank you! I'd love to hear your feedback about our service.";
    }
    else if (strstr(msg, "bye") || strstr(msg, "exit") || strstr(msg, "quit"))
    {
        *intentIndex = -1;
        return "Goodbye! Have a great day.";
    }
    else
    {
        *intentIndex = -1;
        return "I'm not sure I understood that. Could you rephrase?";
    }
}

void chatWithAI()
{
    char message[CQ_SIZE];
    char record[2 * CQ_SIZE];
    int intentIndex;


    printf(" TALK TO AI CHATBOT\n");
    printf(" (type 'bye' to end the chat)\n");


    while (1)
    {
        printf("\nYou: ");
        fgets(message, CQ_SIZE, stdin);
        message[strcspn(message, "\n")] = '\0';

        if (strlen(message) == 0)
        {
            printf("(empty message ignored)\n");
            continue;
        }

        const char *reply = getAIResponse(message, &intentIndex);
        printf("AI : %s\n", reply);

        /* Track this topic on the context stack so we can "go back" later */
        if (intentIndex != -1)
        {
            pushContext(intent[intentIndex]);
        }

        /* Assign a Chat ID for this exchange and store it in the hash table */
        int chatID = nextChatID++;
        int index = hashFunction(chatID);
        int start = index;
        while (hashTable[index].occupied)
        {
            index = (index + 1) % HASH_SIZE;
            if (index == start) break; /* table full, skip storing */
        }
        if (!hashTable[index].occupied)
        {
            hashTable[index].chatID = chatID;
            hashTable[index].occupied = 1;
        }

        /* Save the exchange into Recent Chat History (circular queue) */
        snprintf(record, sizeof(record), "[ID %d] You: %s | AI: %s", chatID, message, reply);

        if (cq_front == -1)
        {
            cq_front = cq_rear = 0;
            strcpy(chat[cq_rear], record);
            cq_count++;
        }
        else
        {
            if (cq_count == CQ_MAX)
                cq_front = (cq_front + 1) % CQ_MAX;
            else
                cq_count++;

            cq_rear = (cq_rear + 1) % CQ_MAX;
            strcpy(chat[cq_rear], record);
        }

        printf("(Saved as Chat ID %d — see 'Recent Chat History' or 'Chat ID Lookup' menus)\n", chatID);

        if (intentIndex == -1 && (strstr(message, "bye") || strstr(message, "exit") || strstr(message, "quit")))
        {
            break;
        }
    }
}

/* ---------------------- MAIN MENU ----------------------------------- */
int main()
{
    int choice;

    while (1)
    {
        printf("   AI CHATBOT CONVERSATION MANAGER\n");

        printf("1. Talk to AI            (Chat Engine)\n");
        printf("2. Chat ID Lookup        (Hashing)\n");
        printf("3. Conversation Flow     (Graph - DFS/BFS)\n");
        printf("4. User Management       (Linked List)\n");
        printf("5. Recent Chat History   (Circular Queue)\n");
        printf("6. Pending Message Queue (Queue)\n");
        printf("7. Conversation Context  (Stack)\n");
        printf("8. Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);
        getchar(); /* consume leftover newline before any fgets() calls */

        switch (choice)
        {
            case 1: chatWithAI();      break;
            case 2: hashingMenu();     break;
            case 3: graphMenu();       break;
            case 4: linkedListMenu();  break;
            case 5: circularQueueMenu(); break;
            case 6: queueMenu();       break;
            case 7: stackMenu();       break;
            case 8:
                printf("Exiting AI Chatbot Conversation Manager...\n");
                return 0;
            default:
                printf("Invalid Choice!\n");
        }
    }

    return 0;
}
