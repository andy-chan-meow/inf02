#include <stdio.h>
int main(){

    char memory[65536];
    char data[256*1024];

    int modelLen = 0; //длина названия модели процессора
    char CPUModel[15];//название процессора
    int hasDigit = 0;//флаг - введено число или нет
    int overflow = 0;//флаг - превышает ли число максимальное значение (100000)
    int digit = 0;//введенная цифра числа
    int n= 0;//итоговое введенное число
    long sum = 0;
    char buff[11];
    int q;//введенный символ

    setbuf(stdin, NULL);
    //по условию название модели процессора длиннее 14 символов ввести нельзя
    printf("Введите модель процессора: ");
     while((q = getchar()) != '\n'  && q != EOF && modelLen < 14){
        if (q == ' '){
            printf("без пробелов\n");
            while ((q = getchar()) != '\n'  && q != EOF);
            return -2;
        }
        if(q == '\n' || q == EOF) {
        printf("Ничего не введено\n");
        return 0;
    }
        CPUModel[modelLen++] = q;
    }
    CPUModel[modelLen++] = '\0';
    //чистим буфер если символов в названии модели оказалось больше  
    if (q != '\n' && q != EOF) {
    while ((q = getchar()) != '\n'  && q != EOF);
    }

    //при нулевой длине названия модели программа завершается
    if (modelLen == 0){
        printf("Ничего не введено\n");
        return 0;
    } else {
        printf("Модель процессора: %s\n", CPUModel);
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
            return -1;
            
        }
    }
    //N > 100000, завершаем программу, ведь ввод неверный
    if (overflow){
        printf("Число больше 100000\n");
        return 1;
    } 
    //также завершаем программу если ничего не введено    
    else if (!hasDigit){
        printf("Ничего не введено\n");
        return 0;
    } else {
        printf("Введено число %d\n", n);
    }
    //вычисляем сумму и заполняем массивы memory и data
   for (int i = 1 ; i <= n ; i++){
        sum += i;
        memory[i % 65536] = i % 256;
        data[i % (256*1024)] = (sum + i) % 256;
    }

    if (sum == 0){
        printf("Посчитать числа от 1 до %ld будет проблематично\n", sum);
        return 3;
    }else{
        printf("Сумма от 1 до %d: ", n);
        //значение суммы изначально перевернуто, поэтому переворачиваем его обратно
        long tmpsum = sum;     
        int i = 0;
        while(tmpsum != 0){
            buff[i++] = (tmpsum % 10) + '0';
            tmpsum /= 10;
        }
        //Выводим значение в правильнои порядке
    while(i > 0){
        putchar(buff[--i]); 
    }
}
 putchar('\n');

    //Зашифровываем сумму. Шифр n-ная зашифрованная цифра = остаток деления на 10 от суммы n-ного числа суммы и ASCII кода n-ного символа названия модели 
    printf("Зашифрованная сумма: ");
    char strint[20];
    snprintf(strint,sizeof(strint), "%ld", sum);// функция для перевода из числа в строку
    int j = 0;
    while(strint[j] != '\0' && j < 20 ){
        strint[j] = (strint[j] - '0' + CPUModel[j % modelLen]) % 10 + '0';
        j++;
    }
    //отрезаем нули в начале, если они есть
    j = 0;
    while(strint[j] == '0' && j < 20 && strint[j] != '\0'){
        j++;
    }
    //Выводим зашифрованную сумму
    while(strint[j] != '\0' && j < 20){
        putchar(strint[j++]);
    }
    putchar('\n');
    return 0;
} 