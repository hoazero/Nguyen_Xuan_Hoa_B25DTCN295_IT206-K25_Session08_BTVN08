#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Định nghĩa cấu trúc Student để lưu thông tin sinh viên
struct Student {
    int id;              // Mã số sinh viên
    char name[50];       // Tên sinh viên
    int age;             // Tuổi
    float score;         // Điểm số
};

/**
 * Hàm xác định tên lớp từ tên file
 * 
 * BƯỚC 1: XỬ LÝ TÊN FILE ĐỂ XÁC ĐỊNH LỚP
 * - Nhận vào tên file (ví dụ: "classA.txt", "classB.txt", "classC.txt")
 * - Tách phần tên lớp từ tên file để hiển thị trong output
 * - Xử lý các trường hợp: có hoặc không có phần mở rộng .txt
 * 
 * @param filename Tên file đầu vào
 * @param className Buffer để lưu tên lớp (ví dụ: "A", "B", "C")
 */
void extractClassName(const char* filename, char* className) {
    // Copy tên file vào buffer để xử lý
    char temp[100];
    strcpy(temp, filename);
    
    // BƯỚC 1.1: Loại bỏ phần mở rộng .txt nếu có
    // Tìm vị trí dấu chấm cuối cùng trong tên file
    char* dot = strrchr(temp, '.');
    if (dot != NULL) {
        *dot = '\0';  // Cắt phần mở rộng
    }
    
    // BƯỚC 1.2: Tách phần tên lớp (ví dụ: "classA" -> "A")
    // Tìm vị trí bắt đầu của chữ cái lớp (sau "class")
    char* classStart = strstr(temp, "class");
    if (classStart != NULL) {
        // Di chuyển con trỏ đến sau từ "class" (5 ký tự)
        classStart += 5;
        strcpy(className, classStart);
    } else {
        // Nếu không tìm thấy "class", sử dụng toàn bộ tên file
        strcpy(className, temp);
    }
}

/**
 * Hàm đọc danh sách sinh viên từ file
 * 
 * BƯỚC 2: ĐỌC DỮ LIỆU TỪ FILE ĐƯỢC CHỈ ĐỊNH
 * - Mở file với tên do người dùng nhập vào
 * - Kiểm tra file có tồn tại và có thể mở được không
 * - Đọc từng dòng trong file và parse dữ liệu
 * - Xử lý các trường hợp: dòng trống, định dạng sai, file rỗng
 * 
 * @param students Mảng để lưu danh sách sinh viên đọc được
 * @param filename Tên file cần đọc
 * @return Số lượng sinh viên đọc được, hoặc 0 nếu có lỗi
 */
int readStudentsFromFile(struct Student students[], const char* filename) {
    // BƯỚC 2.1: MỞ FILE ĐỂ ĐỌC
    // Sử dụng hàm fopen với mode "r" (read) để mở file ở chế độ đọc
    FILE *file = fopen(filename, "r");
    
    // BƯỚC 2.2: KIỂM TRA FILE CÓ MỞ ĐƯỢC KHÔNG
    // Nếu file == NULL nghĩa là file không tồn tại hoặc không có quyền đọc
    if (file == NULL) {
        printf("Khong the mo file %s\n", filename);
        printf("Vui long kiem tra lai ten file!\n");
        return 0;  // Trả về 0 để báo lỗi
    }
    
    // BƯỚC 2.3: KHỞI TẠO BIẾN ĐẾM SỐ LƯỢNG SINH VIÊN
    int count = 0;           // Số lượng sinh viên đã đọc được
    char line[200];          // Buffer để đọc từng dòng trong file
    
    // BƯỚC 2.4: ĐỌC TỪNG DÒNG TRONG FILE
    // Sử dụng vòng lặp while với fgets để đọc từng dòng cho đến hết file
    while (fgets(line, sizeof(line), file) != NULL) {
        // BƯỚC 2.4.1: BỎ QUA DÒNG TRỐNG
        // Kiểm tra nếu dòng chỉ chứa ký tự xuống dòng hoặc ký tự null
        if (line[0] == '\n' || line[0] == '\0') {
            continue;  // Bỏ qua dòng này và đọc dòng tiếp theo
        }
        
        // BƯỚC 2.4.2: PARSE DỮ LIỆU TỪ DÒNG
        // Định dạng mỗi dòng: "id name age score"
        // Sử dụng sscanf để đọc các giá trị từ chuỗi
        // %d: đọc số nguyên (id)
        // %s: đọc chuỗi (name - chỉ đọc được 1 từ)
        // %d: đọc số nguyên (age)
        // %f: đọc số thực (score)
        int parsed = sscanf(line, "%d %s %d %f", 
                           &students[count].id,
                           students[count].name,
                           &students[count].age,
                           &students[count].score);
        
        // BƯỚC 2.4.3: KIỂM TRA DỮ LIỆU ĐỌC ĐƯỢC CÓ HỢP LỆ KHÔNG
        // sscanf trả về số lượng giá trị đọc được thành công
        // Nếu đọc được đủ 4 giá trị (id, name, age, score) thì dữ liệu hợp lệ
        if (parsed == 4) {
            count++;  // Tăng số lượng sinh viên đã đọc được
            
            // BƯỚC 2.4.4: GIỚI HẠN SỐ LƯỢNG SINH VIÊN TỐI ĐA
            // Để tránh tràn mảng, kiểm tra nếu đã đọc đủ 100 sinh viên thì dừng
            if (count >= 100) {
                printf("Canh bao: Chi doc duoc toi da 100 sinh vien!\n");
                break;  // Thoát khỏi vòng lặp
            }
        }
        // Nếu parsed != 4, nghĩa là dòng không đúng định dạng, bỏ qua dòng đó
    }
    
    // BƯỚC 2.5: ĐÓNG FILE SAU KHI ĐỌC XONG
    // Luôn nhớ đóng file để giải phóng tài nguyên hệ thống
    fclose(file);
    
    // BƯỚC 2.6: TRẢ VỀ SỐ LƯỢNG SINH VIÊN ĐÃ ĐỌC ĐƯỢC
    return count;
}

/**
 * Hàm hiển thị danh sách sinh viên của một lớp
 * 
 * BƯỚC 3: HIỂN THỊ DỮ LIỆU ĐÃ ĐỌC ĐƯỢC
 * - Xác định tên lớp từ tên file
 * - In tiêu đề với tên lớp
 * - Duyệt qua mảng sinh viên và in thông tin từng sinh viên
 * - Định dạng output theo yêu cầu: "id name age score"
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param n Số lượng sinh viên trong mảng
 * @param filename Tên file để xác định tên lớp
 */
void displayStudents(struct Student students[], int n, const char* filename) {
    char className[50];
    
    // BƯỚC 3.1: XÁC ĐỊNH TÊN LỚP TỪ TÊN FILE
    // Gọi hàm extractClassName để lấy tên lớp (A, B, hoặc C)
    extractClassName(filename, className);
    
    // BƯỚC 3.2: IN TIÊU ĐỀ DANH SÁCH
    // Hiển thị "Danh sách sinh viên lớp X:" với X là tên lớp
    printf("Danh sach sinh vien lop %s:\n", className);
    
    // BƯỚC 3.3: KIỂM TRA CÓ SINH VIÊN NÀO KHÔNG
    // Nếu n == 0 nghĩa là không đọc được sinh viên nào
    if (n == 0) {
        printf("Khong co sinh vien nao trong file!\n");
        return;  // Kết thúc hàm sớm
    }
    
    // BƯỚC 3.4: DUYỆT QUA MẢNG VÀ IN THÔNG TIN TỪNG SINH VIÊN
    // Sử dụng vòng lặp for để duyệt từ sinh viên đầu tiên đến cuối cùng
    for (int i = 0; i < n; i++) {
        // In thông tin sinh viên theo định dạng: "id name age score"
        // %.1f để hiển thị điểm số với 1 chữ số thập phân
        printf("%d %s %d %.1f\n", 
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].score);
    }
}

/**
 * Hàm main - điểm vào chính của chương trình
 * 
 * BƯỚC 4: XỬ LÝ NHIỀU FILE KHÁC NHAU
 * - Chương trình có thể đọc dữ liệu từ nhiều file khác nhau (classA.txt, classB.txt, classC.txt)
 * - Người dùng nhập tên file muốn đọc
 * - Chương trình sẽ đọc và hiển thị dữ liệu từ file đó
 * - Có thể chạy lại chương trình với file khác mà không cần sửa code
 */
int main() {
    // BƯỚC 4.1: KHAI BÁO BIẾN
    struct Student students[100];  // Mảng để lưu tối đa 100 sinh viên
    char filename[100];            // Buffer để lưu tên file do người dùng nhập
    int n;                          // Số lượng sinh viên đọc được từ file
    
    // BƯỚC 4.2: NHẬP TÊN FILE TỪ NGƯỜI DÙNG
    // Hiển thị thông báo yêu cầu người dùng nhập tên file
    printf("Nhap ten file: ");
    
    // Đọc tên file từ bàn phím
    // Sử dụng fgets thay vì scanf để đọc được cả chuỗi có khoảng trắng
    // stdin là luồng đầu vào chuẩn (bàn phím)
    if (fgets(filename, sizeof(filename), stdin) == NULL) {
        printf("Loi khi doc ten file!\n");
        return 1;  // Thoát chương trình với mã lỗi
    }
    
    // BƯỚC 4.3: XỬ LÝ CHUỖI TÊN FILE
    // fgets sẽ đọc cả ký tự xuống dòng '\n', cần loại bỏ nó
    // Tìm vị trí ký tự xuống dòng và thay bằng ký tự null
    size_t len = strlen(filename);
    if (len > 0 && filename[len - 1] == '\n') {
        filename[len - 1] = '\0';  // Loại bỏ ký tự xuống dòng
    }
    
    // BƯỚC 4.4: ĐỌC DỮ LIỆU TỪ FILE
    // Gọi hàm readStudentsFromFile để đọc danh sách sinh viên từ file
    // Hàm này sẽ xử lý tất cả các bước: mở file, đọc dữ liệu, parse, đóng file
    n = readStudentsFromFile(students, filename);
    
    // BƯỚC 4.5: KIỂM TRA KẾT QUẢ ĐỌC FILE
    // Nếu n > 0 nghĩa là đọc được ít nhất 1 sinh viên
    if (n > 0) {
        // BƯỚC 4.6: HIỂN THỊ DANH SÁCH SINH VIÊN
        // Gọi hàm displayStudents để in danh sách sinh viên đã đọc được
        // Hàm này sẽ xác định tên lớp và hiển thị theo định dạng yêu cầu
        displayStudents(students, n, filename);
    } else {
        // Nếu n == 0, có thể do file không tồn tại hoặc file rỗng
        printf("Khong doc duoc du lieu tu file %s\n", filename);
    }
    
    // BƯỚC 4.7: KẾT THÚC CHƯƠNG TRÌNH
    return 0;  // Trả về 0 để báo chương trình chạy thành công
}

