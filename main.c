#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_OFFERS 100
#define NAME_LEN 30

typedef struct {
    char productName[NAME_LEN];
    char vendorName[NAME_LEN];
    float packPrice;
    int unitsInPack;
    float unitCost;
} VendorOffer;

static void trim_newline(char *str) {
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r' || str[len - 1] == ' ')) {
        str[--len] = '\0';
    }
}

static int equals_ignore_case(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

static void read_line(const char *prompt, char *buffer, size_t size) {
    while (1) {
        printf("%s", prompt);
        if (!fgets(buffer, (int)size, stdin)) {
            buffer[0] = '\0';
            return;
        }
        trim_newline(buffer);
        if (buffer[0] != '\0') {
            return;
        }
        printf("Input cannot be empty. Please try again.\n");
    }
}

static int read_positive_int(const char *prompt) {
    char line[128];
    int value;
    char extra;
    while (1) {
        printf("%s", prompt);
        if (!fgets(line, sizeof(line), stdin)) {
            return 1;
        }
        if (sscanf(line, " %d %c", &value, &extra) == 1 && value > 0) {
            return value;
        }
        printf("Invalid input. Units in pack must be greater than 0.\n");
    }
}

static float read_non_negative_float(const char *prompt) {
    char line[128];
    float value;
    char extra;
    while (1) {
        printf("%s", prompt);
        if (!fgets(line, sizeof(line), stdin)) {
            return 0.0f;
        }
        if (sscanf(line, " %f %c", &value, &extra) == 1 && value >= 0.0f) {
            return value;
        }
        printf("Invalid input. Pack price must be >= 0.\n");
    }
}

static int compare_by_unit_cost(const void *a, const void *b) {
    const VendorOffer *offerA = (const VendorOffer *)a;
    const VendorOffer *offerB = (const VendorOffer *)b;

    if (offerA->unitCost < offerB->unitCost) return -1;
    if (offerA->unitCost > offerB->unitCost) return 1;
    return strcmp(offerA->vendorName, offerB->vendorName);
}

int main(void) {
    VendorOffer offers[MAX_OFFERS];
    int count = 0;

    int n = read_positive_int("Enter number of offers to store: ");
    if (n > MAX_OFFERS) {
        printf("Capping at maximum %d offers.\n", MAX_OFFERS);
        n = MAX_OFFERS;
    }

    for (int i = 0; i < n; i++) {
        printf("\n--- Offer %d ---\n", i + 1);
        read_line("Product name: ", offers[count].productName, sizeof(offers[count].productName));
        read_line("Vendor name:  ", offers[count].vendorName, sizeof(offers[count].vendorName));
        offers[count].packPrice = read_non_negative_float("Pack price:   ");
        offers[count].unitsInPack = read_positive_int("Units in pack: ");

        if (offers[count].unitsInPack > 0 && offers[count].packPrice >= 0.0f) {
            offers[count].unitCost = offers[count].packPrice / (float)offers[count].unitsInPack;
            count++;
        }
    }

    char query[NAME_LEN];
    printf("\n");
    read_line("Enter product name to compare: ", query, sizeof(query));

    VendorOffer matching[MAX_OFFERS];
    int matchCount = 0;

    for (int i = 0; i < count; i++) {
        if (equals_ignore_case(offers[i].productName, query)) {
            matching[matchCount++] = offers[i];
        }
    }

    if (matchCount == 0) {
        printf("No offers found for \"%s\".\n", query);
        return 0;
    }

    qsort(matching, (size_t)matchCount, sizeof(VendorOffer), compare_by_unit_cost);

    printf("\nOffers for \"%s\" (sorted best-to-worst by unit cost):\n", query);
    printf("%-4s %-20s %10s %7s %11s  %s\n",
           "#", "Vendor", "Price", "Units", "Unit Cost", "Note");
    printf("--------------------------------------------------------------------\n");

    for (int i = 0; i < matchCount; i++) {
        const char *tag = (i == 0) ? "<-- BEST DEAL" : "";
        printf("%-4d %-20s %10.2f %7d %11.4f  %s\n",
               i + 1,
               matching[i].vendorName,
               matching[i].packPrice,
               matching[i].unitsInPack,
               matching[i].unitCost,
               tag);
    }

    return 0;
}
