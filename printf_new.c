#include <stdarg.h>
#include <unistd.h>
#include <stdio.h>
// pourcentage: %c, %s, %p, %d, %o, %u, %x

typedef struct s_pointer { // structure pour créer des pointeurs sur fonctions
    char flags;
    int (*pt)(va_list);
} t_pointer;

int my_strlen(char *word) { // taille d'une string
    int index = 0;
    while (word[index] != '\0')
        index++;
    return index;
}

// Fonction générique : écrit un nombre non signé dans une base donnée
// Pas de malloc : un buffer sur la pile suffit (64 bits en base 2 max)
static int print_base(long number, int base, char *charset) {
    char buffer[64];
    int index = 0;
    int count;

    if (number == 0) { // gère le cas 0
        write(1, "0", 1);
        return 1;
    }
    while (number) {
        buffer[index++] = charset[number % base]; // stocke les chiffres à l'envers
        number /= base;
    }
    count = index;
    while (index > 0) { // écrit dans le bon ordre
        index--;
        write(1, &buffer[index], 1);
    }
    return count;
}

// %c
int characters(va_list args) {
    char letter = (char)va_arg(args, int);
    write(1, &letter, 1);
    return 1;
}

// %s
int char_star(va_list args) {
    char *word = va_arg(args, char *);

    if (word == NULL) {
        write(1, "(null)", 6);
        return 6;
    }
    int size = my_strlen(word);
    write(1, word, size);
    return size;
}

// %p
int void_star(va_list args) {
    long number = (long)va_arg(args, void *);

    write(1, "0x", 2);
    return 2 + print_base(number, 16, "0123456789abcdef"); // affiche 0x0 si NULL
}

// %u
int posipi_number(va_list args) {
    int number = va_arg(args, int);
    return print_base(number, 10, "0123456789");
}

// %d
int number(va_list args) {
    long n = va_arg(args, int); // long pour gérer INT_MIN sans overflow
    int sign = 0;

    if (n < 0) {
        write(1, "-", 1);
        sign = 1;
        n = -n;
    }
    return sign + print_base((long)n, 10, "0123456789");
}

// %o
int octal_number(va_list args) {
    int n = va_arg(args, int);
    return print_base(n, 8, "01234567");
}

// %x
int hexa_number(va_list args) {
    int n = va_arg(args, int);
    return print_base(n, 16, "0123456789abcdef"); // minuscules comme le vrai printf
}

int my_printf(char *string, ...) {
    va_list list;
    va_start(list, string);

    t_pointer pointer_function[] = {
        {'d', number},
        {'c', characters},
        {'s', char_star},
        {'p', void_star},
        {'u', posipi_number},
        {'o', octal_number},
        {'x', hexa_number},
        {0, 0}
    };

    int inside_string = 0;
    int index;
    int size = 0;
    int found;

    while (string[inside_string] != '\0') {
        if (string[inside_string] == '%' && string[inside_string + 1] != '\0') {
            inside_string++;

            if (string[inside_string] == '%') { // gère %%
                write(1, "%", 1);
                size++;
            } else {
                index = 0;
                found = 0;
                while (pointer_function[index].flags != 0) {
                    if (string[inside_string] == pointer_function[index].flags) {
                        size += pointer_function[index].pt(list);
                        found = 1;
                        break;
                    }
                    index++;
                }
                if (!found) { // spécificateur inconnu : on l'affiche tel quel
                    write(1, "%", 1);
                    write(1, &string[inside_string], 1);
                    size += 2;
                }
            }
        } else {
            write(1, &string[inside_string], 1);
            size++;
        }
        inside_string++;
    }
    va_end(list);
    return size;
}

int main() {
//    int selene = 42;
//    my_printf("char : %c\n", 'A');
//   my_printf("char_star : %s\n", "graouuh");
//    my_printf("null : %s\n", (char *)NULL);
//    my_printf("number : %d\n", selene);
//    my_printf("zero : %d / neg : %d / min : %d\n", 0, -42, -2147483648);
//    my_printf("posipi : %u\n", selene);
//    my_printf("octal : %o\n", selene);
//    my_printf("hexa : %x\n", selene);
//    my_printf("hexa neg : %x\n", -1);
//    my_printf("void_star : %p\n", &selene);
//    my_printf("pourcent : 100%%\n");
    return 0;
}