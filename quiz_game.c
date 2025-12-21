/*
 * QUIZ GAME - Chương trình trắc nghiệm với giao diện console
 * Ngôn ngữ: C
 * Tác giả: Quiz Game Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_NAME_LENGTH 50
#define QUESTIONS_TO_ASK 5
#define MAX_SCORES 100

// Cấu trúc lưu trữ câu hỏi
typedef struct {
    char question[200];
    char optionA[100];
    char optionB[100];
    char optionC[100];
    char optionD[100];
    char correctAnswer; // 'A', 'B', 'C', hoặc 'D'
} Question;

// Cấu trúc lưu trữ điểm số
typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Score;

// Khai báo các hàm
void showWelcomeScreen();
void initializeQuestions(Question questions[]);
void playGame(Question questions[], int numQuestions);
void showQuestion(Question q, int questionNum, int totalQuestions);
int getPlayerAnswer();
void showResult(char playerName[], int score, int totalQuestions);
void saveScoreToFile(char playerName[], int score);
void showScoreBoard();
void clearScreen();
void pauseScreen();
void printBorder(int width, char ch);
void printCenteredText(char text[], int width);

// Mảng lưu trữ câu hỏi
Question questionBank[MAX_QUESTIONS];
Score scoreBoard[MAX_SCORES];
int scoreCount = 0;

/*
 * Hàm main - Điểm bắt đầu chương trình
 */
int main() {
    // Khởi tạo bộ sinh số ngẫu nhiên
    srand(time(NULL));
    
    // Khởi tạo ngân hàng câu hỏi
    initializeQuestions(questionBank);
    
    // Hiển thị màn hình chào mừng
    showWelcomeScreen();
    
    // Bắt đầu chơi game
    playGame(questionBank, MAX_QUESTIONS);
    
    return 0;
}

/*
 * Hàm hiển thị màn hình chào mừng
 */
void showWelcomeScreen() {
    clearScreen();
    
    int width = 70;
    char title[] = "QUIZ GAME";
    char subtitle[] = "Chao mung den voi tro choi trac nghiem!";
    
    // Vẽ khung trên
    printBorder(width, '=');
    printf("\n");
    
    // Tiêu đề chính
    printCenteredText(title, width);
    printf("\n");
    printCenteredText(subtitle, width);
    printf("\n");
    
    // Vẽ khung dưới
    printBorder(width, '=');
    printf("\n\n");
    
    printf("  Huong dan:\n");
    printf("  - Ban se duoc hoi 5 cau hoi ngau nhien\n");
    printf("  - Moi cau dung: +1 diem\n");
    printf("  - Nhap A, B, C hoac D de chon dap an\n");
    printf("  - Ket qua se duoc luu vao bang xep hang\n\n");
    
    pauseScreen();
}

/*
 * Hàm khởi tạo ngân hàng câu hỏi
 */
void initializeQuestions(Question questions[]) {
    // Câu hỏi 1
    strcpy(questions[0].question, "Thu do cua Viet Nam la thanh pho nao?");
    strcpy(questions[0].optionA, "Ho Chi Minh");
    strcpy(questions[0].optionB, "Hanoi");
    strcpy(questions[0].optionC, "Da Nang");
    strcpy(questions[0].optionD, "Hai Phong");
    questions[0].correctAnswer = 'B';
    
    // Câu hỏi 2
    strcpy(questions[1].question, "Nguyen nhan chinh gay ra hien tuong nong len toan cau?");
    strcpy(questions[1].optionA, "Khi CO2 tang cao trong khi quyen");
    strcpy(questions[1].optionB, "Mat troi nong hon");
    strcpy(questions[1].optionC, "Dong dat");
    strcpy(questions[1].optionD, "Song than");
    questions[1].correctAnswer = 'A';
    
    // Câu hỏi 3
    strcpy(questions[2].question, "Ai la tac gia cua 'Truyen Kieu'?");
    strcpy(questions[2].optionA, "Nguyen Du");
    strcpy(questions[2].optionB, "Ho Xuan Huong");
    strcpy(questions[2].optionC, "Nguyen Trai");
    strcpy(questions[2].optionD, "Nguyen Binh Khiem");
    questions[2].correctAnswer = 'A';
    
    // Câu hỏi 4
    strcpy(questions[3].question, "Hang tinh nao gan Trai Dat nhat?");
    strcpy(questions[3].optionA, "Sao Kim");
    strcpy(questions[3].optionB, "Sao Thuy");
    strcpy(questions[3].optionC, "Sao Hoa");
    strcpy(questions[3].optionD, "Mat Trang");
    questions[3].correctAnswer = 'D';
    
    // Câu hỏi 5
    strcpy(questions[4].question, "Nguyen tu co bao nhieu thanh phan chinh?");
    strcpy(questions[4].optionA, "2 (Proton va Electron)");
    strcpy(questions[4].optionB, "3 (Proton, Neutron va Electron)");
    strcpy(questions[4].optionC, "4 (Proton, Neutron, Electron va Quark)");
    strcpy(questions[4].optionD, "1 (Chi co Electron)");
    questions[4].correctAnswer = 'B';
    
    // Câu hỏi 6
    strcpy(questions[5].question, "Dong song nao dai nhat Viet Nam?");
    strcpy(questions[5].optionA, "Song Hong");
    strcpy(questions[5].optionB, "Song Cuu Long");
    strcpy(questions[5].optionC, "Song Dong Nai");
    strcpy(questions[5].optionD, "Song Da");
    questions[5].correctAnswer = 'B';
    
    // Câu hỏi 7
    strcpy(questions[6].question, "Nguoi dau tien buoc len Mat Trang la ai?");
    strcpy(questions[6].optionA, "Yuri Gagarin");
    strcpy(questions[6].optionB, "Neil Armstrong");
    strcpy(questions[6].optionC, "Buzz Aldrin");
    strcpy(questions[6].optionD, "John Glenn");
    questions[6].correctAnswer = 'B';
    
    // Câu hỏi 8
    strcpy(questions[7].question, "Ngay Quoc Khanh Viet Nam la ngay nao?");
    strcpy(questions[7].optionA, "30/4");
    strcpy(questions[7].optionB, "1/5");
    strcpy(questions[7].optionC, "2/9");
    strcpy(questions[7].optionD, "19/5");
    questions[7].correctAnswer = 'C';
    
    // Câu hỏi 9
    strcpy(questions[8].question, "Ngon ngu lap trinh nao duoc su dung trong chuong trinh nay?");
    strcpy(questions[8].optionA, "Java");
    strcpy(questions[8].optionB, "Python");
    strcpy(questions[8].optionC, "C");
    strcpy(questions[8].optionD, "C++");
    questions[8].correctAnswer = 'C';
    
    // Câu hỏi 10
    strcpy(questions[9].question, "Gia tri cua so PI (lam tron 2 chu so) la bao nhieu?");
    strcpy(questions[9].optionA, "3.12");
    strcpy(questions[9].optionB, "3.14");
    strcpy(questions[9].optionC, "3.16");
    strcpy(questions[9].optionD, "3.18");
    questions[9].correctAnswer = 'B';
}

/*
 * Hàm chơi game chính
 */
void playGame(Question questions[], int numQuestions) {
    clearScreen();
    
    char playerName[MAX_NAME_LENGTH];
    int score = 0;
    int selectedIndices[QUESTIONS_TO_ASK];
    int used[MAX_QUESTIONS] = {0}; // Đánh dấu câu hỏi đã chọn
    
    // Nhập tên người chơi
    printf("\n");
    printBorder(70, '=');
    printf("\n");
    printCenteredText("NHAP TEN NGUOI CHOI", 70);
    printf("\n");
    printBorder(70, '=');
    printf("\n\n");
    
    printf("  Ten cua ban: ");
    fgets(playerName, MAX_NAME_LENGTH, stdin);
    // Loại bỏ ký tự xuống dòng
    playerName[strcspn(playerName, "\n")] = 0;
    
    // Chọn ngẫu nhiên 5 câu hỏi
    int count = 0;
    while (count < QUESTIONS_TO_ASK) {
        int index = rand() % numQuestions;
        if (used[index] == 0) {
            selectedIndices[count] = index;
            used[index] = 1;
            count++;
        }
    }
    
    // Hiển thị và xử lý từng câu hỏi
    for (int i = 0; i < QUESTIONS_TO_ASK; i++) {
        clearScreen();
        
        int questionIndex = selectedIndices[i];
        showQuestion(questions[questionIndex], i + 1, QUESTIONS_TO_ASK);
        
        char answer = getPlayerAnswer();
        
        // Kiểm tra đáp án
        clearScreen();
        if (answer == questions[questionIndex].correctAnswer || 
            answer == questions[questionIndex].correctAnswer + 32) { // Xử lý chữ thường
            score++;
            printf("\n");
            printBorder(70, '=');
            printf("\n");
            printCenteredText("DUNG ROI! +1 DIEM", 70);
            printf("\n");
            printBorder(70, '=');
            printf("\n\n");
        } else {
            printf("\n");
            printBorder(70, '=');
            printf("\n");
            printCenteredText("SAI ROI!", 70);
            printf("\n");
            char correctMsg[100];
            sprintf(correctMsg, "Dap an dung la: %c", questions[questionIndex].correctAnswer);
            printCenteredText(correctMsg, 70);
            printf("\n");
            printBorder(70, '=');
            printf("\n\n");
        }
        
        pauseScreen();
    }
    
    // Hiển thị kết quả
    showResult(playerName, score, QUESTIONS_TO_ASK);
    
    // Lưu điểm vào file
    saveScoreToFile(playerName, score);
    
    // Hiển thị bảng xếp hạng
    showScoreBoard();
}

/*
 * Hàm hiển thị câu hỏi
 */
void showQuestion(Question q, int questionNum, int totalQuestions) {
    printf("\n");
    printBorder(70, '=');
    printf("\n");
    char header[100];
    sprintf(header, "CAU HOI %d / %d", questionNum, totalQuestions);
    printCenteredText(header, 70);
    printf("\n");
    printBorder(70, '=');
    printf("\n\n");
    
    printf("  %s\n\n", q.question);
    printf("  A. %s\n", q.optionA);
    printf("  B. %s\n", q.optionB);
    printf("  C. %s\n", q.optionC);
    printf("  D. %s\n\n", q.optionD);
    
    printBorder(70, '-');
    printf("\n");
    printf("  Nhap dap an cua ban (A/B/C/D): ");
}

/*
 * Hàm lấy đáp án từ người chơi
 */
int getPlayerAnswer() {
    char answer;
    do {
        scanf(" %c", &answer);
        // Chuyển sang chữ hoa nếu là chữ thường
        if (answer >= 'a' && answer <= 'd') {
            answer = answer - 32;
        }
        if (answer != 'A' && answer != 'B' && answer != 'C' && answer != 'D') {
            printf("  Vui long nhap A, B, C hoac D: ");
        }
    } while (answer != 'A' && answer != 'B' && answer != 'C' && answer != 'D');
    
    return answer;
}

/*
 * Hàm hiển thị kết quả
 */
void showResult(char playerName[], int score, int totalQuestions) {
    clearScreen();
    
    printf("\n");
    printBorder(70, '=');
    printf("\n");
    printCenteredText("KET QUA", 70);
    printf("\n");
    printBorder(70, '=');
    printf("\n\n");
    
    printf("  Ten nguoi choi: %s\n", playerName);
    printf("  So diem dat duoc: %d / %d\n", score, totalQuestions);
    
    // Hiển thị phần trăm
    float percentage = (float)score / totalQuestions * 100;
    printf("  Ti le dung: %.1f%%\n\n", percentage);
    
    // Thông báo khen ngợi
    if (score == totalQuestions) {
        printCenteredText("XUAT SAC! Ban tra loi dung tat ca!", 70);
    } else if (score >= totalQuestions * 0.8) {
        printCenteredText("GIOI LAM! Ban lam rat tot!", 70);
    } else if (score >= totalQuestions * 0.6) {
        printCenteredText("KHA TOT! Tiep tuc co gang!", 70);
    } else {
        printCenteredText("Co gang hon nua ban nhe!", 70);
    }
    
    printf("\n");
    printBorder(70, '=');
    printf("\n\n");
    
    pauseScreen();
}

/*
 * Hàm lưu điểm vào file
 */
void saveScoreToFile(char playerName[], int score) {
    FILE *file = fopen("scores.txt", "a"); // Mở file ở chế độ append
    
    if (file == NULL) {
        printf("  Loi: Khong the mo file de ghi!\n");
        return;
    }
    
    // Ghi tên và điểm vào file
    fprintf(file, "%s|%d\n", playerName, score);
    
    fclose(file);
}

/*
 * Hàm hiển thị bảng xếp hạng
 */
void showScoreBoard() {
    clearScreen();
    
    // Đọc điểm từ file
    FILE *file = fopen("scores.txt", "r");
    scoreCount = 0;
    
    if (file != NULL) {
        char line[200];
        while (fgets(line, sizeof(line), file) && scoreCount < MAX_SCORES) {
            // Tách tên và điểm (định dạng: Tên|Điểm)
            char *token = strtok(line, "|");
            if (token != NULL) {
                strcpy(scoreBoard[scoreCount].name, token);
                token = strtok(NULL, "|");
                if (token != NULL) {
                    scoreBoard[scoreCount].score = atoi(token);
                    scoreCount++;
                }
            }
        }
        fclose(file);
    }
    
    // Sắp xếp bảng xếp hạng theo điểm giảm dần
    for (int i = 0; i < scoreCount - 1; i++) {
        for (int j = i + 1; j < scoreCount; j++) {
            if (scoreBoard[i].score < scoreBoard[j].score) {
                Score temp = scoreBoard[i];
                scoreBoard[i] = scoreBoard[j];
                scoreBoard[j] = temp;
            }
        }
    }
    
    // Hiển thị bảng xếp hạng
    printf("\n");
    printBorder(70, '=');
    printf("\n");
    printCenteredText("BANG XEP HANG", 70);
    printf("\n");
    printBorder(70, '=');
    printf("\n\n");
    
    if (scoreCount == 0) {
        printCenteredText("Chua co diem nao duoc luu!", 70);
        printf("\n");
    } else {
        // In tiêu đề cột
        printf("  %-5s %-40s %-10s\n", "STT", "TEN NGUOI CHOI", "DIEM");
        printBorder(70, '-');
        printf("\n");
        
        // In top 10
        int displayCount = (scoreCount < 10) ? scoreCount : 10;
        for (int i = 0; i < displayCount; i++) {
            printf("  %-5d %-40s %-10d\n", i + 1, scoreBoard[i].name, scoreBoard[i].score);
        }
    }
    
    printf("\n");
    printBorder(70, '=');
    printf("\n\n");
    
    pauseScreen();
}

/*
 * Hàm xóa màn hình (tương thích Windows và Linux)
 */
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

/*
 * Hàm tạm dừng màn hình, chờ người dùng nhấn Enter
 */
void pauseScreen() {
    printf("  Nhan Enter de tiep tuc...");
    // Xóa buffer trước (nếu có ký tự thừa)
    int c;
    // Đọc và bỏ qua các ký tự còn lại trong buffer cho đến khi gặp newline hoặc hết
    while ((c = getchar()) != '\n' && c != EOF);
    // Nếu buffer đã rỗng, getchar() ở trên sẽ đợi Enter mới
}

/*
 * Hàm in đường viền
 */
void printBorder(int width, char ch) {
    for (int i = 0; i < width; i++) {
        printf("%c", ch);
    }
}

/*
 * Hàm in text căn giữa
 */
void printCenteredText(char text[], int width) {
    int len = strlen(text);
    int padding = (width - len) / 2;
    
    for (int i = 0; i < padding; i++) {
        printf(" ");
    }
    printf("%s", text);
    
    // Đảm bảo tổng chiều dài đúng
    int remaining = width - padding - len;
    for (int i = 0; i < remaining; i++) {
        printf(" ");
    }
}

