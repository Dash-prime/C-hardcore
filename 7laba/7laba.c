#include <stdio.h>
#include <string.h>
#include <ctype.h>

int checkPhone(const char phone[]) {
    if (strlen(phone) != 11) {
        return 0;
    }

    for (int i = 0; i < 11; i++) {
        if (!isdigit(phone[i])) {
            return 0;
        }
    }

    return 1; 
}

void formatPhone(const char phone[], char result[]) {
    sprintf(result, "+7 (%c%c%c) %c%c%c-%c%c-%c%c",
            phone[1], phone[2], phone[3],
            phone[4], phone[5], phone[6],
            phone[7], phone[8],           
            phone[9], phone[10]);        
}

// Вывод результата
void printResult(const char phone[]) {
    if (checkPhone(phone)) {
        char formatted[25];
        formatPhone(phone, formatted);
        printf("Результат: %s\n", formatted);
    } else {
        printf("Ошибка: номер должен состоять ровно из 11 цифр.\n");
    }
}

int main(void) {
    char phone[] = "89123456789";
    printResult(phone);

    return 0;
}
