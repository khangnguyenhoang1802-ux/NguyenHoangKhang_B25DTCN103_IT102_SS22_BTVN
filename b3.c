#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX 100

typedef struct BirthdayStruct{
    int day,month,year;
} Birthday;

typedef struct StudentStruct{
    char stuId[10], fullName[50];
    Birthday birthday;
    char address[100], phone[15];
} Student;

Student listStudent[MAX];
int n_students = 0;

void inputNStudents();
int studentIdExisted(char stuId[]);
int validateDay(int day, int month, int year);
int validateMonth(int month);
int validateYear(int year);

void displayStudents();
void addStudentToLast();
void deleteStudentById();
void updateStudentById();
void sortStudentsByName();
void searchStudentById();

int main(){
    int choose;    
    
    while(1){
        system("cls");
        printf("------- MENU ---------");
        printf("\n1. Nhap thong tin sinh vien");
        printf("\n2. Hien thi thong tin sinh vien");
        printf("\n3. Them sinh vien vao cuoi danh sach");
        printf("\n4. Xoa sinh vien theo ma");
        printf("\n5. Cap nhat thong tin sinh vien theo ma sinh vien");
        printf("\n6. Sap xep sinh vien theo ho ten (A-Z)");
        printf("\n7. Tim kiem sinh vien theo ma sinh vien");
        printf("\n8. Thoat");
        
        printf("\nMoi nhap: ");
        scanf("%d",&choose);
        switch(choose){
            case 1:
                inputNStudents();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                addStudentToLast();
                break;
            case 4:
                deleteStudentById();
                break;
            case 5:
                updateStudentById();
                break;
            case 6:
                sortStudentsByName();
                break;
            case 7:
                searchStudentById();
                break;
            case 8:
                exit(0);
            default:
                printf("\nLoi - Khong nhap tu 1 den 8");
        }
    }
}

void inputNStudents(){
    int day,month,year;
    
    do{
        printf("Nhap so sinh vien ban dau: ");
        scanf("%d",&n_students);
        if(n_students<1 || n_students>MAX){
            printf("Loi - nhap so sinh vien khong dung!\n");
        }
    }while(n_students<1 || n_students>MAX);
    
    for(int i=0;i<n_students;i++){
        printf("Nhap thong tin sinh vien thu %d: \n",(i+1));
        Student s;
        fflush(stdin);
        do{
            printf("Nhap ma sinh vien: ");
            gets(s.stuId);
            if(strlen(s.stuId)==0 || strcmp(s.stuId," ")==0){
                printf("Ma sinh vien khong duoc de trong\n");
            }else{
                if(studentIdExisted(s.stuId)==0){
                    printf("Ma sinh vien da ton tai!\n");
                }
            }
        }while(strlen(s.stuId)==0 || strcmp(s.stuId," ") ==0 || studentIdExisted(s.stuId)==0);
        
        do{
            printf("Nhap ho ten sinh vien: ");
            gets(s.fullName);
            if(strlen(s.fullName)==0 || strcmp(s.fullName," ")==0){
                printf("Ho ten sinh vien khong duoc de trong\n");
            }
        }while(strlen(s.fullName)==0 || strcmp(s.fullName," ")==0);
        
        do{
            printf("Nhap ngay sinh: ");
            scanf("%d",&day);
            printf("Nhap thang: ");
            scanf("%d",&month);
            printf("Nhap nam: ");
            scanf("%d",&year);
            if(!validateDay(day,month,year) || !validateMonth(month) || !validateYear(year)){
                printf("Ngay thang nam sinh khong hop le!\n");
            }
        }while(!validateDay(day,month,year) || !validateMonth(month) || !validateYear(year));
        s.birthday.day = day;
        s.birthday.month = month;
        s.birthday.year = year;
        
        do{
            printf("Nhap dia chi sinh vien: ");
            fflush(stdin);
            gets(s.address);
            if(strlen(s.address)==0 || strcmp(s.address," ")==0){
                printf("Dia chi sinh vien khong duoc de trong\n");
            }
        }while(strlen(s.address)==0 || strcmp(s.address," ")==0);
        
        do{
            printf("Nhap so dien thoai cua sinh vien: ");
            gets(s.phone);
            if(strlen(s.phone)==0 || strcmp(s.phone," ")==0){
                printf("So dien thoai cua sinh vien khong duoc de trong\n");
            }
        }while(strlen(s.phone)==0 || strcmp(s.phone," ")==0);
        
        listStudent[i] = s;    
    }
}

void displayStudents(){
    printf("\nThong tin cac sinh vien: \n");
    for(int i=1;i<=111;i++){
        printf("-");
    }
    printf("\n|%-10s|%-30s|%-15s|%-30s|%-20s|\n","MaSV","Ho va ten","Ngay sinh","Dia chi","So DT");
    for(int i=1;i<=111;i++){
        printf("-");
    }
    
    for(int i=0;i<n_students;i++){
        Student s = listStudent[i];
        printf("\n|%-10s|%-30s|%-2d/%-2d/%-9d|%-30s|%-20s|\n",
               s.stuId,s.fullName,
               s.birthday.day,s.birthday.month,s.birthday.year,
               s.address,s.phone);
        for(int i=1;i<=111;i++){
            printf("-");
        }
    }
    
    fflush(stdin);
    getchar();
}

void addStudentToLast(){
    printf("Nhap thong tin sinh vien can them:\n");
    Student s;
    fflush(stdin);
    do{
        printf("Nhap ma sinh vien: ");
        gets(s.stuId);
        if(strlen(s.stuId)==0 || strcmp(s.stuId," ")==0){
            printf("Ma sinh vien khong duoc de trong\n");
        }else{
            if(studentIdExisted(s.stuId)==0){
                printf("Ma sinh vien da ton tai!\n");
            }
        }
    }while(strlen(s.stuId)==0 || strcmp(s.stuId," ") ==0 || studentIdExisted(s.stuId)==0);
        
    do{
        printf("Nhap ho ten sinh vien: ");
        gets(s.fullName);
        if(strlen(s.fullName)==0 || strcmp(s.fullName," ")==0){
            printf("Ho ten sinh vien khong duoc de trong\n");
        }
    }while(strlen(s.fullName)==0 || strcmp(s.fullName," ")==0);
        
    do{
        printf("Nhap ngay sinh: ");
        scanf("%d",&s.birthday.day);
        printf("Nhap thang: ");
        scanf("%d",&s.birthday.month);
        printf("Nhap nam: ");
        scanf("%d",&s.birthday.year);
        if(!validateDay(s.birthday.day,s.birthday.month,s.birthday.year) || !validateMonth(s.birthday.month) || !validateYear(s.birthday.year)){
            printf("Ngay thang nam sinh khong hop le!\n");
        }
    }while(!validateDay(s.birthday.day,s.birthday.month,s.birthday.year) || !validateMonth(s.birthday.month) || !validateYear(s.birthday.year));
    
    do{
        printf("Nhap dia chi sinh vien: ");
        fflush(stdin);
        gets(s.address);
        if(strlen(s.address)==0 || strcmp(s.address," ")==0){
            printf("Dia chi sinh vien khong duoc de trong\n");
        }
    }while(strlen(s.address)==0 || strcmp(s.address," ")==0);
        
    do{
        printf("Nhap so dien thoai cua sinh vien: ");
        gets(s.phone);
        if(strlen(s.phone)==0 || strcmp(s.phone," ")==0){
            printf("So dien thoai cua sinh vien khong duoc de trong\n");
        }
    }while(strlen(s.phone)==0 || strcmp(s.phone," ")==0);
        
    listStudent[n_students] = s;
    n_students++;
    printf("\nDa them sinh vien vao cuoi danh sach!\n");
    fflush(stdin);
    getchar();
}

int studentIdExisted(char stuId[]){
    for(int i=0;i<n_students;i++){
        if(strcmp(listStudent[i].stuId,stuId)==0){
            return 0;
        }
    }
    return 1;
}

int validateDay(int day, int month, int year){
    if(day<1){
        return 0;
    }
    if(month==1 || month==3 || month==5 || month==7 || month==8 || month==10 || month==12){
        if(day>31){
            return 0;
        }
    }
    if(month==4 || month==6 || month==9 || month==11){
        if(day>30){
            return 0;
        }
    }
    if(month==2){
        if(year%4==0){
            if(day>29){
                return 0;
            }
        }else{
            if(day>28){
                return 0;
            }
        }
    }
    return 1;
}

int validateMonth(int month){
    if(month<1 || month>12){
        return 0;
    }
    return 1;
}

int validateYear(int year){
    if(year<1900 || year>2025){
        return 0;
    }
    return 1;
}

void deleteStudentById(){
    char stuId[10];
    printf("Nhap ma sinh vien can xoa: ");
    fflush(stdin);
    gets(stuId);
    
    if(studentIdExisted(stuId)==1){
        printf("\nMa sinh vien can xoa khong ton tai trong danh sach!");
        fflush(stdin);
        getchar();
        return;
    }
    int blDelete = 0;
    for(int i=0;i<n_students;i++){
        if(strcmp(listStudent[i].stuId,stuId)==0){
            for(int j=i;j<n_students-1;j++){
                listStudent[j] = listStudent[j+1];
            }
            n_students--;
            blDelete = 1;
            break;
        }
    }
    
    if(blDelete==0){
        printf("\nLoi - khong xoa duoc sinh vien co ma %s",stuId);
    }else{
        printf("\nDa xoa sinh vien co ma: %s",stuId);
    }
    fflush(stdin);
    getchar();
}

void updateStudentById(){
    char stuId[10];
    printf("Nhap ma sinh vien can cap nhat: ");
    fflush(stdin);
    gets(stuId);

    if(studentIdExisted(stuId)==1){
        printf("\nMa sinh vien khong ton tai!");
        fflush(stdin);
        getchar();
        return;
    }

    for(int i=0;i<n_students;i++){
        if(strcmp(listStudent[i].stuId,stuId)==0){
            Student *s = &listStudent[i];
            int d,m,y;

            printf("Nhap lai thong tin (giu nguyen ma sinh vien).\n");

            do{
                printf("Nhap ho ten sinh vien: ");
                gets(s->fullName);
                if(strlen(s->fullName)==0 || strcmp(s->fullName," ")==0){
                    printf("Ho ten sinh vien khong duoc de trong\n");
                }
            }while(strlen(s->fullName)==0 || strcmp(s->fullName," ")==0);

            do{
                printf("Nhap ngay sinh: ");
                scanf("%d",&d);
                printf("Nhap thang: ");
                scanf("%d",&m);
                printf("Nhap nam: ");
                scanf("%d",&y);
                if(!validateDay(d,m,y) || !validateMonth(m) || !validateYear(y)){
                    printf("Ngay thang nam sinh khong hop le!\n");
                }
            }while(!validateDay(d,m,y) || !validateMonth(m) || !validateYear(y));
            s->birthday.day   = d;
            s->birthday.month = m;
            s->birthday.year  = y;

            do{
                printf("Nhap dia chi sinh vien: ");
                fflush(stdin);
                gets(s->address);
                if(strlen(s->address)==0 || strcmp(s->address," ")==0){
                    printf("Dia chi sinh vien khong duoc de trong\n");
                }
            }while(strlen(s->address)==0 || strcmp(s->address," ")==0);

            do{
                printf("Nhap so dien thoai cua sinh vien: ");
                gets(s->phone);
                if(strlen(s->phone)==0 || strcmp(s->phone," ")==0){
                    printf("So dien thoai cua sinh vien khong duoc de trong\n");
                }
            }while(strlen(s->phone)==0 || strcmp(s->phone," ")==0);

            printf("\nDa cap nhat xong!\n");
            break;
        }
    }
    fflush(stdin);
    getchar();
}

void sortStudentsByName(){
    for(int i=0;i<n_students-1;i++){
        for(int j=i+1;j<n_students;j++){
            if(strcmp(listStudent[i].fullName,listStudent[j].fullName) > 0){
                Student tmp = listStudent[i];
                listStudent[i] = listStudent[j];
                listStudent[j] = tmp;
            }
        }
    }
    printf("\nDa sap xep danh sach theo ho ten (A-Z).\n");
    fflush(stdin);
    getchar();
}

void searchStudentById(){
    char stuId[10];
    printf("Nhap ma sinh vien can tim: ");
    fflush(stdin);
    gets(stuId);

    if(studentIdExisted(stuId)==1){
        printf("\nKhong tim thay sinh vien co ma %s\n",stuId);
        fflush(stdin);
        getchar();
        return;
    }

    for(int i=0;i<n_students;i++){
        if(strcmp(listStudent[i].stuId,stuId)==0){
            Student s = listStudent[i];
            printf("\nThong tin sinh vien tim duoc:\n");
            for(int k=1;k<=111;k++) printf("-");
            printf("\n|%-10s|%-30s|%-2d/%-2d/%-9d|%-30s|%-20s|\n",
                   s.stuId,s.fullName,
                   s.birthday.day,s.birthday.month,s.birthday.year,
                   s.address,s.phone);
            for(int k=1;k<=111;k++) printf("-");
            break;
        }
    }
    fflush(stdin);
    getchar();
}

