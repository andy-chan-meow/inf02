#include <stdio.h>

#define CPUHOMEMODEL "5700U" // модель домашнего процессора  

int main(){

    char memory[65536];
    char data[256*1024];

    int modelLen = 0; //длина названия модели процессора
    char CPUModelCur[20]; //название текущего процессора
    int hasDigit = 0;//флаг - введено число или нет
    int overflow = 0;//флаг - превышает ли число максимальное значение (100000)
    int digit = 0;//введенная цифра числа
    int n= 0;//итоговое введенное число
    long long sum = 0;
    char buff[11];
    int q;//введенный символ
 
    setbuf(stdin, NULL);
    //длина названия процессора ограничена 19 символами
    printf("Введите модель процессора: ");
    while((q = getchar()) != '\n'  && q != EOF && modelLen < 19){
        if (q == ' '){
            printf("без пробелов\n");
            while ((q = getchar()) != '\n'  && q != EOF);
            break;
        }
        if(q == '\n' || q == EOF) {
            printf("Ничего не введено\n");
            break;
        }
        CPUModelCur[modelLen++] = q;
    }
    CPUModelCur[modelLen] = '\0';
    //чистим буфер если символов в названии модели оказалось больше  
    if (q != '\n' && q != EOF) {
        while ((q = getchar()) != '\n'  && q != EOF);
    }
    
    printf("Введите число N (0 < N <= 100000): ");

    //вводим число N (до 100000)
    while((q = getchar()) != '\n'  && q != EOF){
        if (q == ' '){
            printf("без пробелов\n");
            while ((q = getchar()) != '\n'  && q != EOF);
            return -2;
        }
        if (q >= '0' && q <= '9'){
            hasDigit = 1; //обозначаем что ввели цифру
            digit = q - '0'; //переводим введенную цифру из символа в число
            if (n > (100000 - digit) / 10){
                overflow = 1; //если следующая введенная цифра увечит число до значение больше 100000,то обозначаем переполнение 
                break;
            }
            n = n * 10 + digit;
        } else {
            printf("Неверный ввод\n");
            while ((q = getchar()) != '\n' && q != EOF);
            return 1;
            
        }
    }
    //N > 100000, завершаем программу, ведь ввод неверный
    if (overflow){
        printf("Число больше 100000\n");
        return -3;
    } 
    //также завершаем программу если ничего не введено    
    else if (!hasDigit){
        printf("Ничего не введено\n");
        return 0;
    } 
    //и если введен 0
    else if (n == 0){
        printf("Посчитать числа от 1 до %d будет проблематично\n", n);
        return -3;
    
    } else {
        printf("Введено число %d\n", n);
    }
    //вычисляем сумму и заполняем массивы memory и data
    int i;
    for ( i = 1 ; i <= n ; i++){
        sum += i;
        memory[i % 65536] = i % 256;
        data[i % (256*1024)] = (sum + i) % 256;
    }

    printf("Сумма от 1 до %d: ", n);
    //значение суммы изначально перевернуто, поэтому переворачиваем его обратно
    long tmpsum = sum;     
    i = 0;
    while(tmpsum != 0){
        buff[i++] = (tmpsum % 10) + '0';
        tmpsum /= 10;
    }
    //Выводим значение в правильнои порядке
    while(i > 0){
        putchar(buff[--i]); 
    }

    putchar('\n');
    char strint[20];
    snprintf(strint,sizeof(strint), "%lld", sum);// функция для перевода из числа в строку
    char strint2[20];
    for(int i = 0 ; i < 20; i++){
        strint2[i] = strint[i];
    }

    //при нулевой длине названия модели процессора выводится только сумма, зашифрованная с помощью названия домашнего процессора
    if (modelLen == 0){
        printf("Ничего не введено\n");
        printf("Зашифрованная сумма домашнего процессора: ");
        int j = 0;
        while(strint2[j] != '\0' && j < 20 ){
            strint2[j] = ('0' + ((strint2[j] - '0') + CPUHOMEMODEL[j % 5]) % 10);
            putchar(strint2[j++]);
        }
        putchar('\n');
        return 0;
    } else {
        printf("Модель текущего процессора: %s\n", CPUModelCur);
    }
    
    int flag = 1;
    if (modelLen == 5){
        for (int k = 0 ; k < 5 ; k++){
            if (CPUHOMEMODEL[k] != CPUModelCur[k]){
                flag = 0;
                break;
            }
        }
    } else {
        flag = 0;
    }

    //Зашифровываем сумму. Шифр n-ная зашифрованная цифра = остаток деления на 10 от суммы n-ного числа суммы и ASCII кода n-ного символа названия модели 
    printf("Зашифрованная сумма: ");
    int j = 0;
    while(strint[j] != '\0' && j < 20 ){
        strint[j] = ('0' + ((strint[j] - '0') + CPUModelCur[j % modelLen]) % 10);
        putchar(strint[j++]);
    }
    if (!flag){
        putchar('\n');
        printf("Зашифрованная сумма домашнего процессора: ");
        j = 0;
        while(strint2[j] != '\0' && j < 20 ){
            strint2[j] = ('0' + ((strint2[j] - '0') + CPUHOMEMODEL[j % 5]) % 10);
            putchar(strint2[j++]);
        }
    }
    putchar('\n');
    return 0;
} 