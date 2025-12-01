#include <stdio.h>
#include <string.h>

#define MAX_EMP 100
#define PAGE_SIZE 3

typedef struct{
    char empId[50];
    char name[50];
    char position[50];
    double baseSalary;
    int workDay;
} Employee;

typedef struct {
    char empId[50];
    char date[20];
} TimeSheet;

Employee empList[MAX_EMP];
int empCount = 0;

TimeSheet timeSheetList[1000];
int timeSheetCount = 0;


void trim(char *s) {
    int len = strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\n')) {
        s[len - 1] = '\0';
        len--;
    }
    int i = 0;
    while (s[i] == ' ') i++;

    if (i > 0) {
        int j = 0;
        while (s[i + j] != '\0') {
            s[j] = s[i + j];
            j++;
        }
        s[j] = '\0';
    }
}

void inputString(char *str, int maxLen, char *message) {
    while (1) {
        printf("%s", message);
        fgets(str, maxLen, stdin);
        trim(str);

        if (strlen(str) == 0) {
            printf("Khong duoc de trong! Hay nhap lai!\n");
            continue;
        }
        return;
    }
}

// 
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++)
        if (str[i] >= 'A' && str[i] <= 'Z')
            str[i] += 32;
}


// 1. Them nhan vien
void addEmployee() {
    if (empCount >= MAX_EMP) {
        printf("Danh sach nhan vien da day!\n");
        return;
    }

    Employee emp;

    // Nhap mã NV
    while(1){
        inputString(emp.empId, sizeof(emp.empId), "Nhap ma nhan vien: ");
        if(emp.empId[0] == '-') {
            printf("Ma nhan vien khong hop le!\n");
            continue;
        }

        int found = 0;
        for(int i=0;i<empCount;i++){
            if(strcmp(empList[i].empId, emp.empId) == 0){
                found = 1;
                break;
            }
        }
        if(found){
            printf("Ma nhan vien da ton tai! Nhap lai.\n");
            continue;
        }
        break;
    }

    inputString(emp.name, sizeof(emp.name), "Nhap ten nhan vien: ");
    inputString(emp.position, sizeof(emp.position), "Nhap chuc vu: ");

    // Nhap luong
    while(1){
        char temp[50];
        inputString(temp, sizeof(temp), "Nhap luong co ban: ");
        if(sscanf(temp, "%lf", &emp.baseSalary) != 1 || emp.baseSalary <= 0){
            printf("Luong khong hop le. Nhap lai.\n");
            continue;
        }
        break;
    }

    emp.workDay = 0;
    empList[empCount++] = emp;

    printf("Da them nhan vien thanh cong!\n");
}


// 2.Cap nhap
void updateEmployee() {
    if(empCount == 0){
        printf("Danh sach nhan vien trong!\n");
        return;
    }

    char searchEmpId[50];
    inputString(searchEmpId, sizeof(searchEmpId), "Nhap ma nhan vien can cap nhat: ");

    int index = -1;
    for(int i=0;i<empCount;i++){
        if(strcmp(empList[i].empId, searchEmpId) == 0){
            index = i; break;
        }
    }

    if(index == -1){
        printf("Khong tim thay nhan vien.\n");
        return;
    }

    inputString(empList[index].position, sizeof(empList[index].position), "Nhap chuc vu moi: ");

    while(1){
        char temp[50];
        inputString(temp, sizeof(temp), "Nhap luong co ban moi: ");
        double newSalary;
        if(sscanf(temp, "%lf", &newSalary) != 1 || newSalary <= 0){
            printf("Luong khong hop le.\n");
            continue;
        }
        empList[index].baseSalary = newSalary;
        break;
    }

    printf("Cap nhat thanh cong!\n");
}


// 3.Xoa nhan vien
void deleteEmployee() {
    if(empCount == 0){
        printf("Danh sach trong!\n");
        return;
    }

    char deleteEmpId[50];
    inputString(deleteEmpId, sizeof(deleteEmpId), "Nhap ma nhan vien can xoa: ");

    int index = -1;
    for(int i=0;i<empCount;i++){
        if(strcmp(empList[i].empId, deleteEmpId)==0){
            index = i; break;
        }
    }

    if(index == -1){
        printf("Khong tim thay nhan vien.\n");
        return;
    }

    for(int i=index;i<empCount-1;i++)
        empList[i] = empList[i+1];

    empCount--;
    printf("Xoa nhan vien thanh cong!\n");
}


// 4.Hien thi phan trang
void displayEmployeesPage() {
    if(empCount == 0){
        printf("Danh sach trong.\n");
        return;
    }

    int totalPages = (empCount + PAGE_SIZE - 1)/PAGE_SIZE;
    int page;
    while(1){
        char temp[20];
        printf("Co %d trang. Nhap trang muon xem: ", totalPages);
        fgets(temp, sizeof(temp), stdin);

        if(sscanf(temp,"%d",&page)==1 && page>=1 && page<=totalPages)
            break;

        printf("So trang khong hop le.\n");
    }

    int start = (page-1)*PAGE_SIZE;
    int end = (start + PAGE_SIZE > empCount ? empCount : start+PAGE_SIZE);

    printf("\n===== DANH SACH TRANG %d/%d =====\n", page, totalPages);

    for(int i=start;i<end;i++){
        printf("Ma NV: %s | Ten: %s | Chuc vu: %s | Luong: %.2lf | Ngay cong: %d\n",
               empList[i].empId, empList[i].name, empList[i].position,
               empList[i].baseSalary, empList[i].workDay);
    }
}


// 5.Tim theo ten
void searchEmployeeById() {

    if(empCount == 0){
        printf("Danh sach trong!\n");
        return;
    }

    char searchName[50];
    inputString(searchName, sizeof(searchName), "Nhap ten nhan vien can tim: ");

    char lowerSearch[50];
    strcpy(lowerSearch, searchName);
    toLowerCase(lowerSearch);

    int index = -1;

    for(int i=0;i<empCount;i++){
        char tempName[50];
        strcpy(tempName, empList[i].name);
        toLowerCase(tempName);

        if(strcmp(tempName, lowerSearch)==0){
            index = i;
            break;
        }
    }

    if(index == -1){
        printf("Khong tim thay nhan vien.\n");
        return;
    }

    printf("\n===== KET QUA =====\n");
    printf("Ma NV: %s | Ten: %s | Chuc vu: %s | Luong: %.2lf | Ngay cong: %d\n",
           empList[index].empId, empList[index].name, empList[index].position,
           empList[index].baseSalary, empList[index].workDay);
}


// 6. Sap xep
void sortEmployeesBySalary() {
    if(empCount == 0){
        printf("Danh sach trong!\n");
        return;
    }

    int order;
    char temp[10];
    inputString(temp, sizeof(temp), "1: Tang dan | 2: Giam dan: ");

    if(sscanf(temp,"%d",&order)!=1 || (order!=1 && order!=2)){
        printf("Lua chon khong hop le.\n");
        return;
    }

    for(int i=0;i<empCount-1;i++){
        for(int j=0;j<empCount-i-1;j++){
            int swap = 0;
            if(order==1 && empList[j].baseSalary > empList[j+1].baseSalary) swap=1;
            if(order==2 && empList[j].baseSalary < empList[j+1].baseSalary) swap=1;
            if(swap){
                Employee tmp = empList[j];
                empList[j] = empList[j+1];
                empList[j+1] = tmp;
            }
        }
    }

    printf("Da sap xep xong!\n");
}


// 7.Cham cong
int isValidDate(char *date) {
    if(strlen(date) != 10) return 0;
    if(date[2] != '/' || date[5] != '/') return 0;

    int d,m,y;
    if(sscanf(date,"%d/%d/%d",&d,&m,&y) != 3) return 0;

    if(d<1 || d>31) return 0;
    if(m<1 || m>12) return 0;
    if(y<1900) return 0;

    return 1;
}

void checkInTime() {
    if(empCount == 0){
        printf("Khong co nhan vien!\n");
        return;
    }

    char checkInEmpId[50];
    char checkInDate[20];

    inputString(checkInEmpId, sizeof(checkInEmpId), "Nhap ma nhan vien: ");

    // Kiem tra NV 
    int empIndex = -1;
    for(int i=0;i<empCount;i++){
        if(strcmp(empList[i].empId, checkInEmpId)==0){
            empIndex = i; break;
        }
    }

    if(empIndex == -1){
        printf("Khong tim thay nhan vien.\n");
        return;
    }

    inputString(checkInDate, sizeof(checkInDate), "Nhap ngay cham cong: ");

    if(!isValidDate(checkInDate)){
        printf("Ngay khong hop le! Dinh dang dd/mm/yyyy\n");
        return;
    }

    for(int i=0;i<timeSheetCount;i++){
        if(strcmp(timeSheetList[i].empId, checkInEmpId)==0 &&
           strcmp(timeSheetList[i].date, checkInDate)==0){
            printf("Ngay nay da duoc cham cong truoc do!\n");
            return;
        }
    }

    strcpy(timeSheetList[timeSheetCount].empId, checkInEmpId);
    strcpy(timeSheetList[timeSheetCount].date, checkInDate);
    timeSheetCount++;

    empList[empIndex].workDay++;

    printf("Cham cong thanh cong!\n");
}


// 8. Bang cong
void viewPersonalTimeSheet() {
    if(empCount == 0){
        printf("Danh sach trong!\n");
        return;
    }

    char viewEmpId[50];
    inputString(viewEmpId, sizeof(viewEmpId), "Nhap ma nhan vien: ");

    int exists = 0;
    for(int i=0;i<empCount;i++){
        if(strcmp(empList[i].empId, viewEmpId)==0){
            exists = 1; break;
        }
    }

    if(!exists){
        printf("Khong ton tai nhan vien.\n");
        return;
    }

    printf("\n===== BANG CONG CUA %s =====\n", viewEmpId);
    printf("ID Log | Ngay cham  | Trang thai\n");
    printf("-----------------------------------\n");

    int count = 0;
    for(int i=0;i<timeSheetCount;i++){
        if(strcmp(timeSheetList[i].empId, viewEmpId)==0){
            printf("%-6d | %-10s | Di lam\n", count+1, timeSheetList[i].date);
            count++;
        }
    }

    if(count == 0)
        printf("Khong co du lieu cham cong.\n");
}


// ========================= MAIN =========================
int main() {
    int choice;
    char temp[10];

    do {
        printf("\n====== MENU ======\n");
        printf("1. Them nhan vien moi\n");
        printf("2. Cap nhat ho so nhan vien\n");
        printf("3. Xoa nhan vien\n");
        printf("4. Hien thi danh sach\n");
        printf("5. Tra cuu theo ten (khong phan biet hoa/thuong)\n");
        printf("6. Sap xep theo luong\n");
        printf("7. Cham ngay cong\n");
        printf("8. Xem bang cham cong\n");
        printf("9. Thoat chuong trinh\n");
        printf("==================\n");

        inputString(temp, sizeof(temp), "Nhap lua chon: ");
        sscanf(temp, "%d", &choice);

        switch(choice){
            case 1: addEmployee(); break;
            case 2: updateEmployee(); break;
            case 3: deleteEmployee(); break;
            case 4: displayEmployeesPage(); break;
            case 5: searchEmployeeById(); break;
            case 6: sortEmployeesBySalary(); break;
            case 7: checkInTime(); break;
            case 8: viewPersonalTimeSheet(); break;
            case 9: printf("Thoat chuong trinh.\n"); break;
            default: printf("Lua chon khong hop le.\n");
        }
    } while(choice != 9);

    return 0;
}

