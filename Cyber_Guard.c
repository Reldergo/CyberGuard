#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#define MAX 100
#define SIZE 200

typedef struct {
    int id;
    char sender[50];
    char content[SIZE];
} Message;

typedef struct {
    Message  data[MAX];
    int front;
    int rear;
    int count;
} Queue;

typedef struct Report {
    int messageID;
    char reporter[50];    //written by Tanjila Chowdhury
    char reason[SIZE];
    char status[30];
    struct Report *next;
} Report;

typedef struct {
    int messageID;
    char sender[50];
    char action[30];
} History;

typedef struct {
    int totalMsg;
    int normalMsg;
    int harmfulMsg;
    int totalReports;
    int reviewedMsg;
    int removedMsg;
} Stats;

    char keywords[][20] = {"dumb", "fat", "slut ", " kill your self ","slurs" "busterd","nude"};
    int  keywordCount = 5;
    int nextMsgID = 1;

    History   history[MAX];
    int top = -1;

void getInput(char buf[], int size) {
    if (fgets(buf, size, stdin) != NULL) {
        buf[strcspn(buf, "\n")] = '\0';
}
}

void initQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

void enqueue(Queue *q, Message m) {
    if (q->count == MAX) {
    printf("Moderation queue is full!\n");
    return;
    }
    q->rear = (q->rear + 1) % MAX;
    q->data[q->rear] = m;
    q->count++;
    printf("Message added to moderation queue.\n");
}

    int dequeue(Queue *q, Message *m) {
    if (q->count == 0) return 0;
    *m = q->data[q->front];
    q->front = (q->front + 1) % MAX;  //Prionty
    q->count--;
    return 1;
}

    int checkHarmful(char msg[]) {
    char temp[SIZE];
    strcpy(temp, msg);

    for (int i = 0; temp[i] != '\0'; i++) {
        temp[i] = tolower((unsigned char)temp[i]);
    }

    for (int i = 0; i < keywordCount; i++) {
        if (strstr(temp, keywords[i]) != NULL) {
    return 1;
        }
    }
    return 0;
}

    void submitMessage(Queue *q, Stats *s) {
    Message m;
    m.id = nextMsgID++;

    printf("\nEnter Sender ID: ");
    getInput(m.sender, sizeof(m.sender));

    printf("Enter Message: ");
    getInput(m.content, sizeof(m.content));

    s->totalMsg++;

    printf("\n--- Content Analysis ---\n");
    printf("Message ID: M%d | Sender: %s\n", m.id, m.sender);

    if (checkHarmful(m.content)) {
        printf("Status:  POTENTIALLY HARMFUL\n");
        s->harmfulMsg++;
        enqueue(q, m);
    } else {
        printf("Status: NORMAL\nMessage accepted.\n");
        s->normalMsg++;
    }
    printf("Queue Size: %d\n", q->count);
}

void submitReport(Report **head, Stats *s) {
    Report *newNode = (Report *)malloc(sizeof(Report));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("\nEnter Message ID: ");
    scanf("%d", &newNode->messageID);
    getchar(); // clear newline

    printf("Enter Reporter ID: ");
    getInput(newNode->reporter,
    sizeof(newNode->reporter));

    printf("Enter Report Reason: ");
    getInput(newNode->reason, sizeof(newNode->reason));

    strcpy(newNode->status, "Pending");
    newNode->next = *head;
    *head = newNode;

    s->totalReports++;
    printf("Report submitted.\n");
}

void viewReports(Report *head) {
    printf("\n--- User Reports ---\n");
    if (head == NULL) {
    printf("No reports found.\n");
    return;
    }

    Report *curr = head;
    while (curr != NULL) {
    printf("\nMessage ID: M%d\nReporter: %s\nReason: %s\nStatus: %s\n",
    curr->messageID, curr->reporter, curr->reason, curr->status);
    curr = curr->next;
    }
}

void updateReportStatus(Report *head, int id, char status[]) {
    Report *curr = head;
    while (curr != NULL) {
    if (curr->messageID == id) {
        strcpy(curr->status, status);
    }
        curr = curr->next;
    }
}

void pushHistory(int id, char sender[], char action[]) {
    if (top == MAX - 1) {
        printf("History stack is full!\n");
        return;
    }
    top++;
    history[top].messageID = id;
    strcpy(history[top].sender, sender);
    strcpy(history[top].action, action);
}

void viewHistory() {
    printf("\n--- Moderation History ---\n");
    if (top == -1) {
        printf("No history available.\n");
        return;
    }

    for (int i = top; i >= 0; i--) {
        printf("\nMessage ID: M%d | Sender: %s | Action: %s\n",
               history[i].messageID, history[i].sender, history[i].action);
    }
}

void reviewQueue(Queue *q, Stats *s, Report *head) {
    Message m;
    int choice;

    if (!dequeue(q, &m)) {
        printf("\nModeration queue is empty!\n");
        return;
    }

    printf("\n--- Moderation Review ---\n");
    printf("Message ID: M%d\nSender: %s\nMessage: %s\n", m.id, m.sender, m.content);
    printf("\n1. Approve\n2. Remove\n3. Warn User\nEnter choice: ");
    scanf("%d", &choice);

    getchar();

    if (choice == 1) {
        printf("Message approved.\n");
        pushHistory(m.id, m.sender, "Approved");
        updateReportStatus(head, m.id, "Reviewed");

    } else if (choice == 2) {
        printf("Message removed.\n");
        pushHistory(m.id, m.sender, "Removed");
        updateReportStatus(head, m.id, "Removed");
        s->removedMsg++;
    } else if (choice == 3) {
        printf("Warning sent.\n");
        pushHistory(m.id, m.sender, "Warned");
        updateReportStatus(head, m.id, "Reviewed");
    } else {
        printf("Invalid choice,   returning message to queue.\n");
        q->front = (q->front - 1 + MAX) % MAX;
        q->data[q->front] = m;
        q->count++;
        return;
    }

    s->reviewedMsg++;
    printf("Remaining queue size: %d\n", q->count);
}

void showStats(Queue *q, Stats s) {
    printf("\n--- Project Statistics ---\n");
    printf("Total Messages: %d\n", s.totalMsg);
    printf("Normal Messages: %d\n", s.normalMsg);
    printf("Harmful Messages: %d\n", s.harmfulMsg);
    printf("Total Reports: %d\n", s.totalReports);
    printf("Reviewed Messages: %d\n", s.reviewedMsg);
    printf("Removed Messages: %d\n", s.removedMsg);
    printf("Pending in Queue: %d\n", q->count);
}

int main() {
    Queue q;
    Report *head = NULL;
    Stats s = {0, 0, 0, 0, 0, 0};
    int choice;

    initQueue(&q);

    do {
        printf("\n=== Cyberbullying Detection System ===\n");
        printf("1. Submit New Message\n");
        printf("2. Submit Content Report\n");
        printf("3. Review Moderation Queue\n");
        printf("4. View All Reports\n");
        printf("5. View Moderation History\n");
        printf("6. View Statistics\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
    case 1: submitMessage(&q, &s); break;
            case 2: submitReport(&head, &s); break;
    case 3: reviewQueue(&q, &s, head); break;
            case 4: viewReports(head); break;
    case 5: viewHistory(); break;
            case 6: showStats(&q, s); break;
    case 0: printf("Exiting...\n"); break;
            default: printf("Invalid option!\n");
    }
} while (choice != 0);

    return 0;
}
