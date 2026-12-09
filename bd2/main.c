#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOGS 200
#define DATA_FILE "data/weather.txt"

typedef struct {
    char date[16];    
    float temp;        
    float wind;        
    char note[64];   
} WeatherLog;

// Function prototypes
void loadData(WeatherLog logs[], int *count, const char *filename);
void saveData(const WeatherLog logs[], int count, const char *filename);
void addRecord(WeatherLog logs[], int *count);
void deleteRecord(WeatherLog logs[], int *count);
void viewAll(const WeatherLog logs[], int count);
void searchByDate(const WeatherLog logs[], int count);
void sortColdest(WeatherLog logs[], int count);
float recursiveTempSum(const WeatherLog logs[], int n);
void monthlyAverage(const WeatherLog logs[], int count);
float celsiusToFahrenheit(float c);
const char *classifyTemp(float c);
int readInt(const char *prompt, int minVal, int maxVal);
float readFloat(const char *prompt, float minVal, float maxVal);
void readWord(const char *prompt, char *out, size_t maxLen);
void clearInputBuffer(void);

int main(void) {
    WeatherLog logs[MAX_LOGS];
    int count = 0;
    int choice;

    loadData(logs, &count, DATA_FILE);

    do {
        printf("\n=== TSAG AGAARIIN ODRIIN TEMDEGLEL (BD2) ===\n");
        printf("1. Nemelt bichleg nemekh\n");
        printf("2. Bukh bichlegiig kharakh\n");
        printf("3. Ognoogoor khaikh\n");
        printf("4. Khamgiin khuiten odroor erembelkh\n");
        printf("5. Bichleg ustgakh\n");
        printf("6. Saryn / niit dundaj temparatur\n");
        printf("0. Khadgalad garakh\n");

        choice = readInt("Songoltoo oruulna uu: ", 0, 6);

        switch (choice) {
            case 1: addRecord(logs, &count); break;
            case 2: viewAll(logs, count); break;
            case 3: searchByDate(logs, count); break;
            case 4: sortColdest(logs, count); break;
            case 5: deleteRecord(logs, &count); break;
            case 6: monthlyAverage(logs, count); break;
            case 0: saveData(logs, count, DATA_FILE); break;
        }
    } while (choice != 0);

    return 0;
}

void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int readInt(const char *prompt, int minVal, int maxVal) {
    int val;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &val) == 1) {
            clearInputBuffer();
            if (val >= minVal && val <= maxVal) {
                return val;
            }
            printf("Utga [%d .. %d] hoorond bakh yostoi.\n", minVal, maxVal);
        } else {
            printf("BurUU orolt! Too oruulna uu.\n");
            clearInputBuffer();
        }
    }
}

float readFloat(const char *prompt, float minVal, float maxVal) {
    float val;
    while (1) {
        printf("%s", prompt);
        if (scanf("%f", &val) == 1) {
            clearInputBuffer();
            if (val >= minVal && val <= maxVal) {
                return val;
            }
            printf("Utga [%.1f .. %.1f] hoorond bakh yostoi.\n", minVal, maxVal);
        } else {
            printf("BurUU orolt! Butarhai/bukhel too oruulna uu.\n");
            clearInputBuffer();
        }
    }
}

void readWord(const char *prompt, char *out, size_t maxLen) {
    char buf[128];
    while (1) {
        printf("%s", prompt);
        if (scanf("%127s", buf) == 1) {
            clearInputBuffer();
            size_t len = strlen(buf);
            if (len > 0 && len < maxLen) {
                strcpy(out, buf);
                return;
            }
        } else {
            clearInputBuffer();
        }
        printf("Temdegt mor buruu baina (zai avakhuu, %zu temdegtees baga).\n", maxLen - 1);
    }
}

float celsiusToFahrenheit(float c) {
    return (c * 9.0f / 5.0f) + 32.0f;
}

const char *classifyTemp(float c) {
    if (c <= -25.0f) return "Tas khuiten";
    if (c <= -10.0f) return "Khuiten";
    return "Dulaakhan";
}

void loadData(WeatherLog logs[], int *count, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        *count = 0;
        return;
    }
    int n = 0;
    while (n < MAX_LOGS &&
           fscanf(fp, "%15s %f %f %63s",
                  logs[n].date, &logs[n].temp, &logs[n].wind, logs[n].note) == 4) {
        n++;
    }
    *count = n;
    fclose(fp);
}

void saveData(const WeatherLog logs[], int count, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("Fail khadgalakhad aldaa garlaa: %s\n", filename);
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s %.2f %.2f %s\n",
                logs[i].date, logs[i].temp, logs[i].wind, logs[i].note);
    }
    fclose(fp);
    printf("%d bichlegiig %s faild khadgallaa.\n", count, filename);
}

void addRecord(WeatherLog logs[], int *count) {
    if (*count >= MAX_LOGS) {
        printf("Bichlegiin bagtaamj duursen (%d).\n", MAX_LOGS);
        return;
    }
    WeatherLog item;
    readWord("Ognoo (jishee 2026-12-09): ", item.date, sizeof(item.date));
    item.temp = readFloat("Temparatur C (-50 .. 20): ", -50.0f, 20.0f);
    item.wind = readFloat("Salkhin km/ts (0 .. 200): ", 0.0f, 200.0f);
    readWord("Temdeglel (zai_gui): ", item.note, sizeof(item.note));

    logs[*count] = item;
    (*count)++;
    printf("Bichleg amjilttai nemegdlee.\n");
}

void deleteRecord(WeatherLog logs[], int *count) {
    if (*count == 0) {
        printf("Ustgakh bichleg alga.\n");
        return;
    }
    char target[16];
    readWord("Ustgakh ognoo (YYYY-MM-DD): ", target, sizeof(target));

    int foundIndex = -1;
    for (int i = 0; i < *count; i++) {
        if (strcmp(logs[i].date, target) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("'%s' ognootoi bichleg oldsongui.\n", target);
        return;
    }

    for (int i = foundIndex; i < *count - 1; i++) {
        logs[i] = logs[i + 1];
    }
    (*count)--;
    printf("'%s' ognootoi bichleg ustlaa.\n", target);
}

void viewAll(const WeatherLog logs[], int count) {
    if (count == 0) {
        printf("Bichleg baihgui baina.\n");
        return;
    }
    printf("\n%-12s | %-9s | %-9s | %-8s | %-13s | %s\n",
           "Ognoo", "Celsius", "Fahrenh.", "Salkhin", "Angilal", "Temdeglel");
    printf("-------------------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-12s | %9.2f | %9.2f | %8.2f | %-13s | %s\n",
               logs[i].date,
               logs[i].temp,
               celsiusToFahrenheit(logs[i].temp),
               logs[i].wind,
               classifyTemp(logs[i].temp),
               logs[i].note);
    }
}

void searchByDate(const WeatherLog logs[], int count) {
    if (count == 0) {
        printf("Khaikh bichleg baihgui baina.\n");
        return;
    }
    char queryDate[16];
    readWord("Khaikh ognoo (YYYY-MM-DD): ", queryDate, sizeof(queryDate));

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(logs[i].date, queryDate) == 0) {
            printf("Oldson: %s | %.2f C (%.2f F) | Salkhin: %.2f km/ts | %s | %s\n",
                   logs[i].date,
                   logs[i].temp,
                   celsiusToFahrenheit(logs[i].temp),
                   logs[i].wind,
                   classifyTemp(logs[i].temp),
                   logs[i].note);
            found = 1;
        }
    }
    if (!found) {
        printf("'%s' ognootoi bichleg oldsongui.\n", queryDate);
    }
}

void sortColdest(WeatherLog logs[], int count) {
    if (count < 2) {
        printf("Erembelekhed khangaltai bichleg alga.\n");
        return;
    }
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (logs[j].temp > logs[j + 1].temp) {
                WeatherLog tmp = logs[j];
                logs[j] = logs[j + 1];
                logs[j + 1] = tmp;
            }
        }
    }
    printf("Khamgiin khuiten odroos ekhlen erembellea.\n");
    viewAll(logs, count);
}

float recursiveTempSum(const WeatherLog logs[], int n) {
    if (n <= 0) {
        return 0.0f;
    }
    return logs[n - 1].temp + recursiveTempSum(logs, n - 1);
}

void monthlyAverage(const WeatherLog logs[], int count) {
    if (count == 0) {
        printf("Dundaj bodokh bichleg alga.\n");
        return;
    }
    char ym[8];
    readWord("Sar (YYYY-MM, jishee 2026-12): ", ym, sizeof(ym));
    if (strlen(ym) < 7) {
        printf("Ognoony format YYYY-MM bakh yostoi.\n");
        return;
    }

    float sum = 0.0f;
    int matched = 0;
    for (int i = 0; i < count; i++) {
        if (strncmp(logs[i].date, ym, 7) == 0) {
            sum += logs[i].temp;
            matched++;
        }
    }

    float totalAvg = recursiveTempSum(logs, count) / (float)count;
    printf("Niit %d bichlegiin dundaj temparatur: %.2f C\n", count, totalAvg);

    if (matched > 0) {
        printf("%s saryn (%d odor) dundaj temparatur: %.2f C\n", ym, matched, sum / (float)matched);
    } else {
        printf("%s sard tokhikh bichleg oldsongui.\n", ym);
    }
}
