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

// Save a new version (write to file)
void save_version(VersionControlSystem* vcs, const char* content) {
    VersionNode* new_node = (VersionNode*)malloc(sizeof(VersionNode));
    if (!new_node) {
        printf("Memory allocation failed!\n");
        return;
    }

    new_node->version_id = vcs->next_version_id++;
    sprintf(new_node->filename, "version_%d.txt", new_node->version_id);
    get_current_timestamp(new_node->timestamp);
    new_node->next = NULL;

    // Write content to file
    FILE* fp = fopen(new_node->filename, "w");
    if (!fp) {
        printf("Error creating file %s!\n", new_node->filename);
        free(new_node);
        return;
    }
    fputs(content, fp);
    fclose(fp);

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
    printf("Version %d saved successfully in %s!\n", new_node->version_id, new_node->filename);
}

// Revert to a previous version
void revert_to_version(VersionControlSystem* vcs, int version_id) {
    VersionNode* current = vcs->head;
    while (current != NULL) {
        if (current->version_id == version_id) {
            vcs->current = current;

            FILE* fp = fopen(current->filename, "r");
            if (!fp) {
                printf("Error reading file %s!\n", current->filename);
                return;
            }
            char buffer[1024];
            fread(buffer, 1, sizeof(buffer)-1, fp);
            buffer[sizeof(buffer)-1] = '\0';
            fclose(fp);

            printf("Reverted to version %d\n", version_id);
            printf("Content:\n%s\n", buffer);
            return;
        }
        current = current->next;
    }
    printf("Version %d not found!\n", version_id);
}

// Compare two versions
void compare_versions(VersionControlSystem* vcs, int version1, int version2) {
    VersionNode* v1 = NULL;
    VersionNode* v2 = NULL;
    VersionNode* current = vcs->head;
    while (current != NULL) {
        if (current->version_id == version1) v1 = current;
        if (current->version_id == version2) v2 = current;
        current = current->next;
    }
    if (!v1 || !v2) {
        printf("One or both versions not found!\n");
        return;
    }

    char content1[5000], content2[5000];
    FILE* f1 = fopen(v1->filename, "r");
    FILE* f2 = fopen(v2->filename, "r");
    if (!f1 || !f2) {
        printf("Error opening version files!\n");
        if (f1) fclose(f1);
        if (f2) fclose(f2);
        return;
    }

    fread(content1, 1, sizeof(content1)-1, f1);
    fread(content2, 1, sizeof(content2)-1, f2);
    content1[sizeof(content1)-1] = '\0';
    content2[sizeof(content2)-1] = '\0';
    fclose(f1);
    fclose(f2);

    printf("\n=== Differences Between Version %d and Version %d ===\n", version1, version2);
    if (strcmp(content1, content2) == 0) {
        printf("No differences found. Content is identical.\n");
    } else {
        int char_diff = 0;
        int len1 = strlen(content1);
        int len2 = strlen(content2);
        int max_len = len1 > len2 ? len1 : len2;

        for (int i = 0; i < max_len; i++) {
            char c1 = (i < len1) ? content1[i] : '\0';
            char c2 = (i < len2) ? content2[i] : '\0';
            if (c1 != c2) char_diff++;
        }

        printf("Total character differences: %d\n", char_diff);
    }
}

// Display version history
void display_version_history(VersionControlSystem* vcs) {
    VersionNode* current = vcs->head;
    if (!current) {
        printf("No version history available!\n");
        return;
    }
    printf("\n=== Version History ===\n");
    while (current != NULL) {
        printf("Version %d - Created: %s - File: %s\n", 
               current->version_id, current->timestamp, current->filename);
        if (current == vcs->current) {
            printf("Status: CURRENT VERSION\n");
        }
        printf("-----------------------------\n");
        current = current->next;
    }
}

// Edit current version (append text)
void edit_current_version(VersionControlSystem* vcs) {
    if (!vcs->current) {
        printf("No current version to edit! Please save a version first.\n");
        return;
    }

    printf("Enter text to append to current version:\n");
    char new_content[1000];
    fgets(new_content, sizeof(new_content), stdin);
    new_content[strcspn(new_content, "\n")] = 0;

    FILE* fp = fopen(vcs->current->filename, "a");
    if (!fp) {
        printf("Error opening file %s!\n", vcs->current->filename);
        return;
    }
    fputs("\n", fp);
    fputs(new_content, fp);
    fclose(fp);

    printf("Content appended to %s successfully!\n", vcs->current->filename);
}
void search_versions(VersionControlSystem* vcs, const char* keyword) {
    if (!vcs->head) {
        printf("No versions available to search.\n");
        return;
    }

    VersionNode* temp = vcs->head;
    int found_any = 0;

    while (temp) {
        FILE* fp = fopen(temp->filename, "r");
        if (!fp) {
            printf("Error opening file %s\n", temp->filename);
            temp = temp->next;
            continue;
        }

        char line[1024];
        int line_num = 1;
        int found_in_file = 0;

        while (fgets(line, sizeof(line), fp)) {
            if (strstr(line, keyword)) {
                if (!found_in_file) {
                    printf("\n🔎 Found in Version %d (%s):\n", temp->version_id, temp->filename);
                    found_in_file = 1;
                    found_any = 1;
                }
                printf("  Line %d: %s", line_num, line);
            }
            line_num++;
        }

        fclose(fp);
        temp = temp->next;
    }

    if (!found_any) {
        printf("\nNo matches found for \"%s\" in any version.\n", keyword);
    }
}
// Delete a specific version
void delete_version(VersionControlSystem* vcs, int version_id) {
    if (!vcs->head) {
        printf("No versions to delete.\n");
        return;
    }

    VersionNode* temp = vcs->head;
    VersionNode* prev = NULL;

    while (temp) {
        if (temp->version_id == version_id) {
            // Unlink the node
            if (prev) {
                prev->next = temp->next;
            } else {
                vcs->head = temp->next;
            }

            // 🔹 Update current pointer safely
            if (vcs->current == temp) {
                // Move current to previous version if it exists, else next, else NULL
                if (prev) {
                    vcs->current = prev;
                } else {
                    vcs->current = vcs->head; 
                }
            }

            // Delete the file
            if (remove(temp->filename) == 0) {
                printf("Deleted version %d and file %s\n", temp->version_id, temp->filename);
            } else {
                printf("Deleted version %d but could not delete file %s\n", temp->version_id, temp->filename);
            }

            free(temp);
            return; // Exit immediately after deletion
        }
        prev = temp;
        temp = temp->next;
    }

    printf("Version %d not found!\n", version_id);
}
// Free all allocated memory
void free_vcs(VersionControlSystem* vcs) {
    VersionNode* current = vcs->head;
    VersionNode* next;
    while (current) {
        next = current->next;
        free(current);
        current = next;
    }
    vcs->head = NULL;
    vcs->current = NULL;
}