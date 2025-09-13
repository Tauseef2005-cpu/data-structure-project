 #include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define maximum lengths for fields
#define MAX_USERNAME 50
#define MAX_PASSWORD 50
#define MAX_WEBSITE 100
#define MAX_ENTRIES 100

// Structure to store password entry
typedef struct PasswordEntry {
    char website[MAX_WEBSITE];
    char username[MAX_USERNAME];
    char encrypted_password[MAX_PASSWORD];
    struct PasswordEntry* next;
} PasswordEntry;

// Structure for the password manager
typedef struct {
    PasswordEntry* head;
    char master_password[MAX_PASSWORD];
} PasswordManager;

// Simple XOR encryption (for demonstration, not secure for production)
void xor_encrypt_decrypt(char* input, char* output, const char* key) {
    int input_len = strlen(input);
    int key_len = strlen(key);
    for (int i = 0; i < input_len; i++) {
        output[i] = input[i] ^ key[i % key_len];
    }
    output[input_len] = '\0';
}

// Initialize password manager
void init_manager(PasswordManager* manager, const char* master_password) {
    manager->head = NULL;
    strncpy(manager->master_password, master_password, MAX_PASSWORD - 1);
    manager->master_password[MAX_PASSWORD - 1] = '\0';
}

// Add a new password entry
void add_entry(PasswordManager* manager, const char* website, const char* username, const char* password) {
    PasswordEntry* new_entry = (PasswordEntry*)malloc(sizeof(PasswordEntry));
    if (!new_entry) {
        printf("Memory allocation failed!\n");
        return;
    }

    strncpy(new_entry->website, website, MAX_WEBSITE - 1);
    new_entry->website[MAX_WEBSITE - 1] = '\0';
    strncpy(new_entry->username, username, MAX_USERNAME - 1);
    new_entry->username[MAX_USERNAME - 1] = '\0';

    // Encrypt the password
    xor_encrypt_decrypt((char*)password, new_entry->encrypted_password, manager->master_password);

    new_entry->next = manager->head;
    manager->head = new_entry;
    printf("Entry added for %s\n", website);
}

// Simulate auto-fill by retrieving and decrypting password
void auto_fill(PasswordManager* manager, const char* website, const char* master_password) {
    if (strcmp(master_password, manager->master_password) != 0) {
        printf("Incorrect master password!\n");
        return;
    }

    PasswordEntry* current = manager->head;
    while (current != NULL) {
        if (strcmp(current->website, website) == 0) {
            char decrypted_password[MAX_PASSWORD];
            xor_encrypt_decrypt(current->encrypted_password, decrypted_password, master_password);
            printf("Auto-fill for %s:\n", website);
            printf("Username: %s\n", current->username);
            printf("Password: %s\n", decrypted_password);
            return;
        }
        current = current->next;
    }
    printf("No entry found for %s\n", website);
}

// Generate a random password
void generate_password(char* password, int length) {
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*";
    int charset_size = strlen(charset);
    srand((unsigned int)time(NULL));

    for (int i = 0; i < length; i++) {
        password[i] = charset[rand() % charset_size];
    }
    password[length] = '\0';
}

// Free memory used by password manager
void free_manager(PasswordManager* manager) {
    PasswordEntry* current = manager->head;
    while (current != NULL) {
        PasswordEntry* temp = current;
        current = current->next;
        free(temp);
    }
    manager->head = NULL;
}

int main() {
    PasswordManager manager;
    char master_password[] = "mySecureMasterPass123";
    init_manager(&manager, master_password);

    // Generate and add a password entry
    char generated_password[16];
    generate_password(generated_password, 15);
    add_entry(&manager, "example.com", "user123", generated_password);

    // Simulate auto-fill
    auto_fill(&manager, "example.com", master_password);
    auto_fill(&manager, "example.com", "wrongPassword"); // Test incorrect master password
    auto_fill(&manager, "nonexistent.com", master_password); // Test nonexistent website

    // Clean up
    free_manager(&manager);
    return 0;
}