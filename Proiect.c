#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 50
#define TEXT_LEN 100
#define INFO_LEN 80
#define MAX_FACULTIES 5
#define MAX_SPECIALIZATIONS 5
#define MAX_APPLICATIONS 1000

typedef struct {
    char name[NAME_LEN];
    int specializationCount;
    char specializations[MAX_SPECIALIZATIONS][NAME_LEN];
} Faculty;

typedef struct {
    char name[NAME_LEN];
    int facultyCount;
    Faculty faculties[MAX_FACULTIES];
} University;

typedef struct {
    char name[NAME_LEN];
    char surname[NAME_LEN];
    int age;
    char highSchool[TEXT_LEN];
    float bacAverage;
    char university[INFO_LEN];
    char faculty[INFO_LEN];
    char specialization[INFO_LEN];
} Application;

const University universities[] = {
    {
        "West University of Timisoara",
        2,
        {
            {"Faculty of Mathematics and Computer Science", 3, {"Computer Science", "Mathematics", "Artificial Intelligence"}},
            {"Faculty of Economics and Business Administration", 3, {"Management", "Marketing", "Finance"}}
        }
    },
    {
        "Polytechnic University of Timisoara",
        2,
        {
            {"Faculty of Automation and Computers", 3, {"Computer Science", "Automation", "Information Technology"}},
            {"Faculty of Electronics, Telecommunications and IT", 3, {"Telecommunications", "Applied Electronics", "Networks"}}
        }
    },
    {
        "University of Bucharest",
        2,
        {
            {"Faculty of Mathematics and Computer Science", 3, {"Computer Science", "Mathematics", "CTI"}},
            {"Faculty of Letters", 3, {"Romanian Language", "English", "Translation Studies"}}
        }
    }
};

const int universityCount = sizeof(universities) / sizeof(universities[0]);

void trimNewline(char *s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') {
        s[len - 1] = '\0';
    }
}

void replaceChar(char *s, char oldChar, char newChar) {
    while (*s) {
        if (*s == oldChar) {
            *s = newChar;
        }
        s++;
    }
}

void readLine(const char *prompt, char *buffer, int size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    trimNewline(buffer);
    replaceChar(buffer, ';', ' ');
}

int readInt(const char *prompt, int min, int max) {
    char line[100];
    int value;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            continue;
        }
        if (sscanf(line, "%d", &value) == 1 && value >= min && value <= max) {
            return value;
        }
        printf("Invalid value. Enter a number between %d and %d.\n", min, max);
    }
}

float readFloat(const char *prompt, float min, float max) {
    char line[100];
    float value;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            continue;
        }
        if (sscanf(line, "%f", &value) == 1 && value >= min && value <= max) {
            return value;
        }
        printf("Invalid value. Enter a number between %.2f and %.2f.\n", min, max);
    }
}

const University *chooseUniversity(void) {
    int i;
    printf("\nAvailable universities:\n");
    for (i = 0; i < universityCount; i++) {
        printf("%d. %s\n", i + 1, universities[i].name);
    }

    return &universities[readInt("Choose university: ", 1, universityCount) - 1];
}

const Faculty *chooseFaculty(const University *u) {
    int i;
    printf("\nAvailable faculties at %s:\n", u->name);
    for (i = 0; i < u->facultyCount; i++) {
        printf("%d. %s\n", i + 1, u->faculties[i].name);
    }

    return &u->faculties[readInt("Choose faculty: ", 1, u->facultyCount) - 1];
}

const char *chooseSpecialization(const Faculty *f) {
    int i;
    printf("\nAvailable specializations at %s:\n", f->name);
    for (i = 0; i < f->specializationCount; i++) {
        printf("%d. %s\n", i + 1, f->specializations[i]);
    }

    return f->specializations[readInt("Choose specialization: ", 1, f->specializationCount) - 1];
}

void fillApplication(Application *app) {
    const University *u = chooseUniversity();
    const Faculty *f = chooseFaculty(u);
    const char *s = chooseSpecialization(f);

    strcpy(app->university, u->name);
    strcpy(app->faculty, f->name);
    strcpy(app->specialization, s);

    printf("\nComplete the candidate form:\n");
    readLine("Name: ", app->name, NAME_LEN);
    readLine("Surname: ", app->surname, NAME_LEN);
    app->age = readInt("Age: ", 15, 100);
    readLine("Graduated high school: ", app->highSchool, TEXT_LEN);
    app->bacAverage = readFloat("Baccalaureate average: ", 1.0f, 10.0f);
}

void saveApplicationToFile(const char *filename, const Application *app) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        return;
    }

    fprintf(file, "%s;%s;%d;%s;%.2f;%s;%s;%s\n",
            app->name,
            app->surname,
            app->age,
            app->highSchool,
            app->bacAverage,
            app->university,
            app->faculty,
            app->specialization);

    fclose(file);
}

int loadApplications(const char *filename, Application apps[], int maxApps) {
    FILE *file = fopen(filename, "r");
    char line[512];
    int count = 0;

    if (file == NULL) {
        return 0;
    }

    while (count < maxApps && fgets(line, sizeof(line), file) != NULL) {
        trimNewline(line);
        if (strlen(line) == 0) {
            continue;
        }

        if (sscanf(line, "%49[^;];%49[^;];%d;%99[^;];%f;%79[^;];%79[^;];%79[^\n]",
                   apps[count].name,
                   apps[count].surname,
                   &apps[count].age,
                   apps[count].highSchool,
                   &apps[count].bacAverage,
                   apps[count].university,
                   apps[count].faculty,
                   apps[count].specialization) == 8) {
            count++;
        }
    }

    fclose(file);
    return count;
}

void printApplication(const Application *app, int index) {
    printf("\nApplication %d\n", index + 1);
    printf("Name: %s %s\n", app->name, app->surname);
    printf("Age: %d\n", app->age);
    printf("Graduated high school: %s\n", app->highSchool);
    printf("Baccalaureate average: %.2f\n", app->bacAverage);
    printf("University: %s\n", app->university);
    printf("Faculty: %s\n", app->faculty);
    printf("Specialization: %s\n", app->specialization);
}

void displayApplications(const Application apps[], int count) {
    int i;
    if (count == 0) {
        printf("\nThere are no completed forms yet.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        printApplication(&apps[i], i);
    }
}

int countByUniversity(const Application apps[], int count, const char *universityName) {
    int i, total = 0;
    for (i = 0; i < count; i++) {
        if (strcmp(apps[i].university, universityName) == 0) {
            total++;
        }
    }
    return total;
}

int countByFaculty(const Application apps[], int count, const char *universityName, const char *facultyName) {
    int i, total = 0;
    for (i = 0; i < count; i++) {
        if (strcmp(apps[i].university, universityName) == 0 &&
            strcmp(apps[i].faculty, facultyName) == 0) {
            total++;
        }
    }
    return total;
}

int countBySpecialization(const Application apps[], int count, const char *universityName, const char *facultyName, const char *specializationName) {
    int i, total = 0;
    for (i = 0; i < count; i++) {
        if (strcmp(apps[i].university, universityName) == 0 &&
            strcmp(apps[i].faculty, facultyName) == 0 &&
            strcmp(apps[i].specialization, specializationName) == 0) {
            total++;
        }
    }
    return total;
}

void statisticsMenu(const Application apps[], int count) {
    int option;

    if (count == 0) {
        printf("\nThere are no applications for statistics.\n");
        return;
    }

    do {
        printf("\n--- Statistics ---\n");
        printf("1. Number of applications for a university\n");
        printf("2. Number of applications for a faculty from a university\n");
        printf("3. Number of applications for a specialization\n");
        printf("0. Back\n");

        option = readInt("Choose option: ", 0, 3);

        if (option == 1) {
            const University *u = chooseUniversity();
            printf("Total applications for %s: %d\n",
                   u->name,
                   countByUniversity(apps, count, u->name));
        } else if (option == 2) {
            const University *u = chooseUniversity();
            const Faculty *f = chooseFaculty(u);
            printf("Total applications for %s - %s: %d\n",
                   u->name,
                   f->name,
                   countByFaculty(apps, count, u->name, f->name));
        } else if (option == 3) {
            const University *u = chooseUniversity();
            const Faculty *f = chooseFaculty(u);
            const char *s = chooseSpecialization(f);
            printf("Total applications for %s - %s - %s: %d\n",
                   u->name,
                   f->name,
                   s,
                   countBySpecialization(apps, count, u->name, f->name, s));
        }
    } while (option != 0);
}

void addApplications(const char *filename) {
    char answer = 'y';

    while (answer == 'y' || answer == 'Y') {
        Application app;
        fillApplication(&app);
        saveApplicationToFile(filename, &app);
        printf("\nApplication saved successfully.\n");

        printf("Apply to another faculty? (y/n): ");
        scanf(" %c", &answer);
        while (getchar() != '\n');
    }
}

int main(int argc, char *argv[]) {
    const char *filename = "applications.txt";
    int option;
    Application applications[MAX_APPLICATIONS];
    int appCount;

    if (argc > 2) {
        printf("Usage: %s [file_name]\n", argv[0]);
        return 1;
    }

    if (argc == 2) {
        filename = argv[1];
    }

    do {
        appCount = loadApplications(filename, applications, MAX_APPLICATIONS);

        printf("\n===== University Admission System =====\n");
        printf("Data file: %s\n", filename);
        printf("1. Add new application\n");
        printf("2. View completed forms\n");
        printf("3. View statistics\n");
        printf("0. Exit\n");

        option = readInt("Choose option: ", 0, 3);

        switch (option) {
            case 1:
                addApplications(filename);
                break;
            case 2:
                displayApplications(applications, appCount);
                break;
            case 3:
                statisticsMenu(applications, appCount);
                break;
            case 0:
                printf("Program closed.\n");
                break;
            default:
                printf("Invalid option.\n");
        }
    } while (option != 0);

    return 0;
}
