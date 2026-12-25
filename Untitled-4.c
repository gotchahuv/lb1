#include <stdio.h>
#include <Windows.h>
#include <locale.h>
#include <limits.h>

int add(long long a, long long b, long long *res){
    if (b>0 && (a>LLONG_MAX-b)){
        return 0;
    }
    if (b<0 && (a<LLONG_MIN-b)){
        return 0;
    }
    *res=a+b;
    return 1;
}

int minus(long long a, long long b, long long *res){
    if (b>0 && (a<LLONG_MIN+b)){
        return 0;
    }
    if (b<0 && (a>LLONG_MAX+b)){
        return 0;
    }
    *res=a-b;
    return 1;
}

int mult(long long a, long long b, long long *res)
{
    if ((a==0) || (b==0)){
        *res=0;
        return 1;
    }
    if (a>0){
        if (b>0){
            if (a>LLONG_MAX/b){
                return 0;
            }
        }
        else{
            if (b<LLONG_MIN/a){
                return 0;
            }
        }
    }
    else {
        if (b>0){
            if (a<LLONG_MIN/b){
                return 0;
            }
        }
        else{
            if(a<LLONG_MAX/b){
                return 0;
            }
        }
    }
    *res=a*b;
    return 1;
}

void dash(){
    for (int i=0;i<50;i++){
        printf("-");
    }
    printf("\n");
}

int check(){//при проверке ввода scanf принимает числа если строка состоит только из цифр возврат 1, если есть лишние символы возврат 0
    int c;
    int error=0;
    while ((c=getchar())!='\n' && c!=EOF){//ПРОВЕРКА СТРОКИ НА СИМВОЛЫ ДО \N
        if (c!=' ' && c!='\t'){
            error=1;
        }
    }
    return !error;
}
long long nod(long long a, long long b) {
    a = (a > 0) ? a : -a;//АЛГОС ЕВКЛИДА
    b = (b > 0) ? b : -b;
    while (b != 0) {
        long long ost = a%b;
        a=b;
        b = ost;
    }
    return a;
}

void vivod_nod(long long numer, long long denom){
    long long del=nod(numer,denom);
    numer=numer/del;
    denom=denom/del;
    if (denom<0){
        denom=-denom;
        numer=-numer;
    }
    if (denom==1){
        dash();
        printf("Ответ: %lld\n",numer);
        dash();
    }
    else{
        dash();
        printf("Ответ: %lld/%lld\n",numer,denom);
        dash();
    }
}

int input_frac(long long *numer, long long *denom){

    if (scanf("%lld / %lld",numer,denom)!=2){
        dash();
        printf("Ошибка ввода\n");
        check();
        dash();
        return 0;
    }
    if (!check()){
        dash();
        printf("Ошибка ввода: лишние символы\n");
        dash();
        return 0;
    }
    if (*denom==0){
        dash();
        printf("Знаменатель не может быть 0\n");
        dash();
        return 0;
    }
    return 1;
}

int main() {
    setlocale(LC_ALL,"Russian");
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    long long numer1;
    long long denom1;
    long long numer2;
    long long denom2;
    char sign;
    long long rez_numer;
    long long rez_denom;
    long long rez1;
    long long rez2;
    long long numer;
    long long denom;
    long long numer3;
    long long denom3;
    long long k;
    long long check_denom3;
    double f;
    int a=1;
    while (a!=0){
        dash();
        printf("Выберите программу\n1.Операции с 2 дробями(-,+,*,:)\n2.Сократить 1 обыкновенную дробь\n3.Проверка на представление дроби в формате конечного десятичного числа\n0.Введение 0 закончит программу\n");
        dash();
        if (scanf("%d",&a)!=1){
            printf("Неправильный ввод выбора\n");
            check();
            continue;
        }
        if (a==0){
            printf("Конец программы\n");
            break;
        }
        if (a == 1) {
            ///1 ПУНКТ ПРОГИ
            printf("Введите 1 дробь(формат a/b, a и b целый числа)\n");
            if (input_frac(&numer1,&denom1)==0){
                continue;
            }
            printf("Введите операцию(+, -, *, /)\n");
            if (scanf(" %c",&sign)!=1){
                printf("Ошибка ввода операции\n");
                check();
                continue;
            }
            if (!check()){
                printf("Ошибка ввода операции\n");
                continue;
            }
            printf("Введите 2 дробь(формат a/b, a и b целый числа)\n");
            if (input_frac(&numer2,&denom2)==0){
                continue;
            }
            if (sign=='+'){
                if (!mult(numer1,denom2,&rez1)){
                    printf("Переполнение при умножении\n");
                    continue;
                }
                if (!mult(numer2,denom1,&rez2)){
                    printf("Переполнение при умножении\n");
                    continue;
                }
                if (!add(rez1,rez2,&rez_numer)){
                    printf("Переполнение при сложении\n");
                    continue;
                }
                if (!mult(denom1,denom2,&rez_denom)){
                    printf("Переполнение при умножении знаменателей\n");
                    continue;
                }
            }
            else if (sign=='-'){
                if (!mult(numer1,denom2,&rez1)){
                    printf("Переполнение при умножении\n");
                    continue;
                }
                if (!mult(numer2,denom1,&rez2)){
                    printf("Переполнение при умножении\n");
                    continue;
                }
                if (!minus(rez1,rez2,&rez_numer)){
                    printf("Переполнение при вычитании\n");
                    continue;
                }
                if (!mult(denom1,denom2,&rez_denom)){
                    printf("Переполнение при умножении знаменателей\n");
                    continue;
                }
            }
            else if (sign=='*'){
                if (!mult(numer1,numer2,&rez_numer)){
                    printf("Переполнение числителя\n");
                    continue;
                }
                if (!mult(denom1,denom2,&rez_denom)){
                    printf("Переполнение знаменателя\n");
                    continue;
                }
            }
            else if (sign=='/'){
                if (numer2==0){
                    printf("На ноль делить нельзя\n");
                    continue;
                }
                if (!mult(numer1,denom2,&rez_numer)){
                    printf("Переполнение числителя\n");
                    continue;
                }
                if (!mult(denom1,numer2,&rez_denom)){
                    printf("Переполнение знаменателя\n");
                    continue;
                }
            }
            else{
                printf("Неправильный знак операции\n");
                continue;
            }
            if (rez_numer==0){
                dash();
                printf("Ответ: 0\n");
                dash();
                printf("\n");
            }
            else{
                vivod_nod(rez_numer,rez_denom);
            }
        }
        else if(a==2){
            ///2 ПУНКТ ПРОГИ
            printf("Введите 1 обыкновенную дробь\n");
            if (input_frac(&numer,&denom)==0){
                continue;
            }
            if (nod(numer, denom)==1) {
                dash();
                printf("Дробь несократима\n");
                dash();
            }
            else{
                vivod_nod(numer, denom);
            }
        }
        else if(a==3){
            ///3 ПУНКТ ПРОГИ
            printf("Введите дробь для представления в конечной десятичной форме\n");
            if (input_frac(&numer3,&denom3)==0){
                continue;
            }
            if (denom3<0){
                denom3=-denom3;
                numer3=-numer3;
            }
            k=nod(numer3,denom3);
            numer3=numer3/k;
            denom3=denom3/k;
            check_denom3=denom3;
            while (check_denom3%2==0){
                check_denom3=check_denom3/2;
            }
            while (check_denom3%5==0){
                check_denom3=check_denom3/5;
            }
            if (check_denom3==1){
                f=(double)numer3/denom3;
                dash();
                printf("Ответ %g\n",f);
                dash();
            }
            else{
                dash();
                printf("Дробь несократимая\n");
                dash();
            }
        }
        else{
            printf("Неправильный ввод выбора\n");
            continue;
        }
    }
    return 0;
}
