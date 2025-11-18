#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <jansson.h>
#include <osdp-packet-decode.h> // int processData()

// Prototype for the function that will receive the parsed data field
void handle_data(char *datafield[]) {
    // Example placeholder implementation
    printf("handle_data() received: %s\n", datafield[0]);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input.jsonl>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    FILE *elaLog = fopen("log.txt", "a+");
    if (elaLog == NULL) {
      fprintf(stderr, "Error: Unable to open log file\n");
      return -1;
    }


    char line[4096];
    while (fgets(line, sizeof(line), fp)) {
        // Remove trailing newline
        line[strcspn(line, "\n")] = '\0';

        json_error_t error;
        json_t *root = json_loads(line, 0, &error);
        if (!root) {
            fprintf(stderr, "JSON parse error: %s\n", error.text);
            continue;
        }

        json_t *timeSec = json_object_get(root, "timeSec");
        json_t *data = json_object_get(root, "data");
        json_t *timeNano = json_object_get(root, "timeNano");

        if (!json_is_string(timeSec) ||
            !json_is_string(data)    ||
            !json_is_string(timeNano)
        ) {
            fprintf(stderr, "Invalid JSON format in line: %s\n", line);
            json_decref(root);
            continue;
        }

        const char *timeSecStr = json_string_value(timeSec);
        printf("timeSec: %s\n", timeSecStr);
        const char *timeNanoStr = json_string_value(timeNano);
        printf("timeNano: %s\n", timeNanoStr);
        const char *dataStr = json_string_value(data);
        printf("data: %s\n", dataStr);

        if (strlen(dataStr) >= 8) {
            fprintf(elaLog, "%s %s", timeSecStr, timeNanoStr);
            processData((char *)dataStr, elaLog);
        }

        // Allocate char* array for datafield
        // char *datafield[1];
        // datafield[0] = strdup(dataStr);
        // Call user handler
        // handle_data(datafield);
        // Cleanup
        //free(datafield[0]);

        json_decref(root);
    }

    fclose(fp);
    return 0;
}

