#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR 50
#define FILE_NAME "가위바위보.txt"

// 플레이어 기록 구조체
typedef struct {
    char name[MAX_STR];
    char student_id[MAX_STR];
    int best_streak;
} PlayerRecord;

// 구조체 포인터(동적 메모리 사용)
PlayerRecord* current_player = NULL;
PlayerRecord* high_score = NULL;

// 함수 선언
void load_highscore();
void save_highscore();
void play_game();
void update_record(int current_streak);

// =====================================
// 메인
// =====================================
int main(void) {
    srand(time(NULL));

    // 구조체 2개를 동적 메모리로 생성
    current_player = (PlayerRecord*)malloc(sizeof(PlayerRecord));
    high_score = (PlayerRecord*)malloc(sizeof(PlayerRecord));

    if (current_player == NULL || high_score == NULL) {
        printf("메모리 할당 실패\n");
        exit(1);
    }

    // 기존 기록 로드
    load_highscore();

    // 플레이어 정보 입력
    printf("==== 가위바위보 최고 기록 도전 ====\n");

    printf("이름을 입력하세요: ");
    fgets(current_player->name, MAX_STR, stdin);
    current_player->name[strcspn(current_player->name, "\n")] = '\0';

    printf("학번을 입력하세요: ");
    fgets(current_player->student_id, MAX_STR, stdin);
    current_player->student_id[strcspn(current_player->student_id, "\n")] = '\0';

    printf("\n현재 최고 기록: %s (%s), %d연승\n\n",
        high_score->name, high_score->student_id, high_score->best_streak);

    // 게임 실행
    play_game();

    // 최고 기록 저장
    save_highscore();

    // 동적 메모리 해제
    free(current_player);
    free(high_score);

    return 0;
}

// =====================================
// 최고 기록 로드
// =====================================
void load_highscore() {
    FILE* fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        // 파일이 없으면 기본값
        strcpy(high_score->name, "없음");
        strcpy(high_score->student_id, "없음");
        high_score->best_streak = 0;
        return;
    }

    fread(high_score, sizeof(PlayerRecord), 1, fp);
    fclose(fp);
}

// =====================================
// 최고 기록 저장
// =====================================
void save_highscore() {
    FILE* fp = fopen(FILE_NAME, "wb");
    if (fp == NULL) {
        printf("파일 저장 오류\n");
        return;
    }

    fwrite(high_score, sizeof(PlayerRecord), 1, fp);
    fclose(fp);

    printf("\n최고 기록이 저장되었습니다.\n");
}

// =====================================
// 최고 기록 갱신
// =====================================
void update_record(int current_streak) {
    if (current_streak > high_score->best_streak) {
        high_score->best_streak = current_streak;
        strcpy(high_score->name, current_player->name);
        strcpy(high_score->student_id, current_player->student_id);

        printf("\n최고 기록 갱신! %d연승!\n", current_streak);
    }
}

// =====================================
// 가위바위보 게임
// =====================================
void play_game() {
    char input[MAX_STR];
    int current_streak = 0;

    while (1) {
        printf("--------------------------------------\n");
        printf("가위 / 바위 / 보 입력 (종료: 종료): ");

        // 입력 받기
        fgets(input, MAX_STR, stdin);
        input[strcspn(input, "\n")] = '\0';  // 개행 제거

        // 종료
        if (strcmp(input, "종료") == 0)
            break;

        // 유효 입력인지 검사
        int user = 0;
        if (strcmp(input, "가위") == 0) user = 1;
        else if (strcmp(input, "바위") == 0) user = 2;
        else if (strcmp(input, "보") == 0)   user = 3;
        else {
            printf("잘못된 입력입니다. '가위', '바위', '보' 중 입력하세요.\n");
            continue;
        }

        // 컴퓨터 선택
        int com = (rand() % 3) + 1;  // 1:가위, 2:바위, 3:보

        // 승부 판정
        if (user == com) {
            printf("→ 무승부!\n");
        }
        else if ((user == 1 && com == 3) || (user == 2 && com == 1) || (user == 3 && com == 2)) {
            printf("→ 승리!\n");
            current_streak++;
        }
        else {
            printf("→ 패배! 연승 초기화됨.\n");
            current_streak = 0;
        }

        printf("현재 연승: %d회\n", current_streak);

        // 최고 기록 갱신 체크
        update_record(current_streak);
    }
}
