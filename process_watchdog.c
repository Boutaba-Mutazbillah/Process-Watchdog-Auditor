#include <stdio.h>
#include <stdlib.h>

int main() {
    const char report_path[] = "..\\reports\\scan_report.txt";

    FILE *report = fopen(report_path, "a");
    if (report == NULL) {
        printf("Subsystem failure: Make sure ..\\reports directory exists.\n");
        return 1;
    }
    fprintf(report, "\n--- New Scan Report ---\n");
    fclose(report); 

    char cmd[256];
    snprintf(cmd, sizeof(cmd), "tasklist /FI \"STATUS eq RUNNING\" >> \"%s\" 2>&1", report_path);
    system(cmd);

    printf("Scan completed successfully.\n");
    return 0;
}
