#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "vcs.h"

// Initialize the version control system
void init_vcs(VersionControlSystem* vcs) {
    vcs->head = NULL;
    vcs->current = NULL;
    vcs->next_version_id = 1;
}
// Get current timestamp as string
void get_current_timestamp(char* timestamp) {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    strftime(timestamp, TIME_STR_LEN, "%Y-%m-%d %H:%M:%S", t);
}
// Save a new version of the document
void save_version(VersionControlSystem* vcs, const char* content) {
    VersionNode* new_node = (VersionNode*)malloc(sizeof(VersionNode));
    if (!new_node) {
        printf("Memory allocation failed!\n");
        return;
    }
    new_node->version_id = vcs->next_version_id++;
    strncpy(new_node->content, content, MAX_CONTENT - 1);
    new_node->content[MAX_CONTENT - 1] = '\0';
    get_current_timestamp(new_node->timestamp);
    new_node->next = NULL;
    if (vcs->head == NULL) {
        vcs->head = new_node;
    } else {
        VersionNode* current = vcs->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
    vcs->current = new_node;
    printf("Version %d saved successfully!\n", new_node->version_id);
}
// Revert to a previous version
void revert_to_version(VersionControlSystem* vcs, int version_id) {
    VersionNode* current = vcs->head;
    
    while (current != NULL) {
        if (current->version_id == version_id) {
            vcs->current = current;
            printf("Reverted to version %d\n", version_id);
            printf("Content: %s\n", current->content);
            return;
        }
        current = current->next;
    }
    
    printf("Version %d not found!\n", version_id);
}
// Compare two versions for character and word differences
void compare_versions(VersionControlSystem* vcs, int version1, int version2) {
    VersionNode* v1 = NULL;
    VersionNode* v2 = NULL;
    VersionNode* current = vcs->head;
    while (current != NULL) {
        if (current->version_id == version1) v1 = current;
        if (current->version_id == version2) v2 = current;
        current = current->next;
    }
    if (v1 == NULL) {
        printf("Version %d not found!\n", version1);
        return;
    }
    if (v2 == NULL) {
        printf("Version %d not found!\n", version2);
        return;
    }
    printf("\n=== Differences Between Version %d and Version %d ===\n", version1, version2);
    if (strcmp(v1->content, v2->content) == 0) {
        printf("No differences found. Content is identical.\n");
    } else {
        // Character difference count
        int char_diff = 0;
        int len1 = strlen(v1->content);
        int len2 = strlen(v2->content);
        int max_len = len1 > len2 ? len1 : len2;
        
        for (int i = 0; i < max_len; i++) {
            char char1 = (i < len1) ? v1->content[i] : '\0';
            char char2 = (i < len2) ? v2->content[i] : '\0';
            if (char1 != char2) {
                char_diff++;
            }
        }
        // Word difference count
        int word_diff = 0;
        char copy1[MAX_CONTENT], copy2[MAX_CONTENT];
        strcpy(copy1, v1->content);
        strcpy(copy2, v2->content);
        // Count words in version 1
        int word_count1 = 0;
        char* token = strtok(copy1, " \t\n");
        while (token != NULL) {
            word_count1++;
            token = strtok(NULL, " \t\n");
        }
        // Count words in version 2
        int word_count2 = 0;
        token = strtok(copy2, " \t\n");
        while (token != NULL) {
            word_count2++;
            token = strtok(NULL, " \t\n");
        }
        // Word difference is the absolute difference in word count
        word_diff = abs(word_count1 - word_count2);
        printf("Total character differences: %d\n", char_diff);
        printf("Total word count difference: %d\n", word_diff);
        printf("Version %d has %d words\n", version1, word_count1);
        printf("Version %d has %d words\n", version2, word_count2);
    }
}
// Display version history with timestamps
void display_version_history(VersionControlSystem* vcs) {
    VersionNode* current = vcs->head;
    if (current == NULL) {
        printf("No version history available!\n");
        return;
    }
    printf("\n=== Version History ===\n");
    while (current != NULL) {
        printf("Version %d - Created: %s\n", current->version_id, current->timestamp);
        printf("Content: %s\n", current->content);
        if (current == vcs->current) {
            printf("Status: CURRENT VERSION\n");
        }
        printf("-----------------------------\n");
        current = current->next;
    }
}
// Edit current version content without creating new version
void edit_current_version(VersionControlSystem* vcs) {
    if (vcs->current == NULL) {
        printf("No current version to edit! Please save a version first.\n");
        return;
    }  
    printf("Current content: %s\n", vcs->current->content);
    printf("Enter new content: ");

    char new_content[MAX_CONTENT];
    fgets(new_content, MAX_CONTENT, stdin);
    new_content[strcspn(new_content, "\n")] = 0; // Remove newline
    
    // Update the current version content directly
    strncpy(vcs->current->content, new_content, MAX_CONTENT - 1);
    vcs->current->content[MAX_CONTENT - 1] = '\0';
    
    printf("Current version updated successfully!\n");
    printf("New content: %s\n", vcs->current->content);
}
// Delete a specific version
void delete_version(VersionControlSystem* vcs, int version_id) {
    VersionNode* current = vcs->head;
    VersionNode* prev = NULL;
    // Special case: deleting the head
    if (current != NULL && current->version_id == version_id) {
        vcs->head = current->next;
        if (vcs->current == current) {
            vcs->current = vcs->head;
        }
        printf("Deleted version %d\n", current->version_id);
        free(current);
        return;
    }
    // Find the node to delete
    while (current != NULL && current->version_id != version_id) {
        prev = current;
        current = current->next;
    }
    if (current == NULL) {
        printf("Version %d not found!\n", version_id);
        return;
    }
    // Unlink the node
    prev->next = current->next;
    if (vcs->current == current) {
        vcs->current = prev;
    }
    printf("Deleted version %d\n", current->version_id);
    free(current);
}
// Free all allocated memory
void free_vcs(VersionControlSystem* vcs) {
    VersionNode* current = vcs->head;
    VersionNode* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    vcs->head = NULL;
    vcs->current = NULL;
}