#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <time.h>
#include <windows.h>

// 콘솔 텍스트 색상 설정 함수
void set_color(int color)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void display_rule(void);
void draw_check02(void);
void reel_series(int r[][3]);
void gotoxy(int x, int y);
int game_progress(int money);
void display_reel(char rc[][3], int r[][3], int index);
void clear_text(void);
void game_control(char reel[][3], int reel_num[][3], int *money);
int return_money(int r[], int betting, int *case_n);

int main(void)
{
	// 릴 기호 6가지
	char reel[6][3] = {"★", "♠", "◆", "♥", "♣", "▲"};
	int i, reel_num[3][3];
	int money = 10000;

	srand((unsigned int)time(NULL));
	system("cls");

	// 타이틀 색상 (노란색)
	set_color(14);
	printf("  슬롯머신 게임\n\n");
	set_color(7);

	display_rule();

	// 릴 헤더 위치 정렬 (x=4, 11, 18)
	gotoxy(4, 5);
	set_color(11); // 하늘색
	printf("릴1    릴2    릴3");
	set_color(7);

	// 슬롯 상자 그리기
	draw_check02();

	for (i = 0; i < 3; i++)
		reel_num[0][i] = rand() % 5;
	reel_series(reel_num);

	do
	{
		game_control(reel, reel_num, &money);
	} while (money > 0);

	gotoxy(1, 21);
	set_color(12); // 빨간색
	printf("소지금이 모두 소진되었습니다. 게임 종료!\n");
	set_color(7);
	return 0;
}

void display_rule(void)
{
	gotoxy(32, 3);
	set_color(14); // 노란색
	printf("   릴1   릴2  릴3   사례금\n");
	gotoxy(32, 4);
	set_color(7);
	printf("--------------------------\n");

	set_color(11); // 하늘색
	gotoxy(32, 5);  printf(" 1: ★    ★    ★   *10\n");
	gotoxy(32, 6);  printf(" 2: ♠    ♠    ♠    *7\n");
	gotoxy(32, 7);  printf(" 3: ◆    ◆    ◆    *5\n");
	gotoxy(32, 8);  printf(" 4: ★    ★   기타   *4\n");
	gotoxy(32, 9);  printf(" 5: ♠    ♠   기타   *3\n");
	gotoxy(32, 10); printf(" 6: ◆    ◆   기타   *3\n");
	gotoxy(32, 11); printf(" 7: ♥    ♥   기타   *3\n");
	gotoxy(32, 12); printf(" 8: ♣    ♣   기타   *2\n");
	gotoxy(32, 13); printf(" 9: ▲    ▲   기타   *1\n");
	set_color(7);
}

// 깨짐 없는 깔끔한 슬롯 박스 그리기
void draw_check02(void)
{
	set_color(9); // 파란색 테두리
	gotoxy(1, 6);  printf("┌──────┬──────┬──────┐");
	gotoxy(1, 7);  printf("│      │      │      │");
	gotoxy(1, 8);  printf("├──────┼──────┼──────┤");
	gotoxy(1, 9);  printf("│      │      │      │");
	gotoxy(1, 10); printf("├──────┼──────┼──────┤");
	gotoxy(1, 11); printf("│      │      │      │");
	gotoxy(1, 12); printf("└──────┴──────┴──────┘");
	set_color(7);
}

void reel_series(int r[][3])
{
	int i, j;
	for (i = 0; i < 3; i++)
		for (j = 0; j < 3; j++)
			r[j][i] = (r[0][i] + j) % 6;
}

void gotoxy(int x, int y)
{
	COORD Pos = { (SHORT)(x - 1), (SHORT)(y - 1) };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), Pos);
}

// 안전한 배팅금액 입력 및 버그 방지 예외 처리 함수
int game_progress(int money)
{
	char input_buf[100];
	int bet = 0;
	int i, is_digit;

	while (1)
	{
		// 키보드 입력 잔여 버퍼 완전 청소
		while (_kbhit()) _getch();

		gotoxy(43, 17);
		set_color(10); // 초록색
		printf("현재 남은 금액 : %d원        ", money);

		gotoxy(1, 17);
		set_color(7);
		printf("배팅금액을 입력하고 Enter를 누르세요.            ");
		gotoxy(1, 19);
		printf("0을 입력하면 종료합니다.                         ");

		gotoxy(1, 18);
		set_color(14); // 노란색
		printf("배팅할 금액 입력>                        ");
		gotoxy(20, 18);

		// 한 줄 전체를 문자열로 안전하게 받기
		if (fgets(input_buf, sizeof(input_buf), stdin) == NULL)
			continue;

		// 개행문자(\n) 제거
		input_buf[strcspn(input_buf, "\r\n")] = '\0';

		// 빈 입력 처리
		if (strlen(input_buf) == 0)
			continue;

		// 문자/특수문자 검사 (숫자 0~9만 허용)
		is_digit = 1;
		for (i = 0; input_buf[i] != '\0'; i++)
		{
			if (input_buf[i] < '0' || input_buf[i] > '9')
			{
				is_digit = 0;
				break;
			}
		}

		if (!is_digit)
		{
			gotoxy(1, 19);
			set_color(12); // 빨간색 경고
			printf("숫자만 입력해 주세요! (문자/특수문자 불가)   ");
			Sleep(1200);
			continue;
		}

		// 문자열을 정수로 변환
		bet = atoi(input_buf);

		// 0 입력 시 게임 종료
		if (bet == 0)
			exit(0);

		// 음수 입력 검사
		if (bet < 0)
		{
			gotoxy(1, 19);
			set_color(12);
			printf("올바른 양수 금액을 입력해 주세요!            ");
			Sleep(1200);
			continue;
		}

		// 소지금 초과 입력 검사
		if (bet > money)
		{
			gotoxy(1, 19);
			set_color(12);
			printf("소지금보다 많은 금액은 배팅할 수 없습니다!  ");
			Sleep(1200);
			continue;
		}

		// 모든 검사 통과
		break;
	}

	// 릴 돌리기 전 잔여 키 입력 비우기
	while (_kbhit()) _getch();

	gotoxy(1, 19);
	set_color(7);
	printf("아무 키나 누르면 릴이 돌아갑니다...            ");
	_getch(); // 아무 키나 누를 때까지 대기

	return bet;
}

// 상자 안 칸 위치에 딱 맞게 정렬 (x=4, 11, 18)
void display_reel(char rc[][3], int r[][3], int index)
{
	int i, j;
	for (i = 0; i < 3; i++)
		for (j = index; j < 3; j++)
		{
			gotoxy(4 + j * 7, 7 + i * 2);
			if (i == 1)
			{
				// 가운데 당첨 라인은 강조색 (노란색)
				set_color(14);
			}
			else
			{
				set_color(7); // 위/아래는 흰색
			}
			printf("%s", rc[r[i][j]]);
		}
	set_color(7);
}

void clear_text(void)
{
	int i, j;
	for (i = 17; i < 20; i++)
	{
		gotoxy(1, i);
		for (j = 0; j < 42; j++)
			printf(" ");
	}
}

void game_control(char reel[][3], int reel_num[][3], int *money)
{
	int i, j, bet, case_num = 0, thank, num[3];
	double pst;
	clock_t start, end;

	display_reel(reel, reel_num, 0);
	bet = game_progress(*money);

	// 스핀 시작 전 잔여 입력 완벽 청소
	while (_kbhit()) _getch();

	for (i = 0; i < 3; i++)
	{
		start = clock();
		do
		{
			for (j = i; j < 3; j++)
				reel_num[0][j] = (reel_num[0][j] + 1) % 6;
			reel_series(reel_num);
			display_reel(reel, reel_num, i);
			Sleep(60);
			end = clock();
			pst = (double)(end - start) / CLK_TCK;
		} while (!_kbhit() || (pst < 1));

		_getch(); // 입력받은 키 소비
		num[i] = reel_num[1][i];
	}

	thank = return_money(num, bet, &case_num);
	if (thank == 0)
		*money -= bet;
	else
		*money += (thank - bet);

	if (case_num)
	{
		gotoxy(43, 18);
		set_color(10); // 초록색 (당첨)
		printf("★ 당첨! [배당:%d] 사례금:%d원   ", case_num, thank);
		set_color(7);
	}
	else
	{
		gotoxy(43, 18);
		set_color(12); // 빨간색 (꽝)
		printf("X 꽝입니다! (-%d원)            ", bet);
		set_color(7);
	}
	clear_text();
}

int return_money(int r[], int betting, int *case_num)
{
	int total = 0;
	if (r[0] == r[1] && r[1] == r[2] && r[0] == r[2])
	{
		if (r[0] == 0)
		{
			total = betting * 10;
			*case_num = 1;
		}
		else if (r[0] == 1)
		{
			total = betting * 7;
			*case_num = 2;
		}
		else if (r[0] == 2)
		{
			total = betting * 5;
			*case_num = 3;
		}
	}
	else if ((r[0] == 0 && r[1] == 0) || (r[1] == 0 && r[2] == 0) || (r[0] == 0 && r[2] == 0))
	{
		total = betting * 4;
		*case_num = 4;
	}
	else if ((r[0] == 1 && r[1] == 1) || (r[1] == 1 && r[2] == 1) || (r[0] == 1 && r[2] == 1))
	{
		total = betting * 3;
		*case_num = 5;
	}
	else if ((r[0] == 2 && r[1] == 2) || (r[1] == 2 && r[2] == 2) || (r[0] == 2 && r[2] == 2))
	{
		total = betting * 3;
		*case_num = 6;
	}
	else if ((r[0] == 3 && r[1] == 3) || (r[1] == 3 && r[2] == 3) || (r[0] == 3 && r[2] == 3))
	{
		total = betting * 3;
		*case_num = 7;
	}
	else if ((r[0] == 4 && r[1] == 4) || (r[1] == 4 && r[2] == 4) || (r[0] == 4 && r[2] == 4))
	{
		total = betting * 2;
		*case_num = 8;
	}
	else if ((r[0] == 5 && r[1] == 5) || (r[1] == 5 && r[2] == 5) || (r[0] == 5 && r[2] == 5))
	{
		total = betting * 1;
		*case_num = 9;
	}
	return total;
}
