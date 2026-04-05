#include <iostream>
using namespace std;

// 3구역 각각 4행 6열로 따로 관리함
// 0이면 빈 좌석, 1이면 예약된 좌석
int seat[3][4][6] = { 0 };
int adultCount = 0;
int childCount = 0;

// 현재 좌석 상태를 구역별로 보여주는 함수
void printSeats() {
    for (int z = 0; z < 3; z++) {
        cout << "\n  1 2 3   4 5 6   (" << z + 1 << "구역)\n";
        cout << "  ---------------\n";
        for (int i = 0; i < 4; i++) {
            cout << "  ";
            for (int j = 0; j < 6; j++) {
                cout << seat[z][i][j];
                if (j == 2)     cout << "   ";  // 3열과 4열 사이 통로
                else if (j < 5) cout << " ";
            }
            cout << "\n";
        }
    }
    cout << "\n";
}

// 좌석을 예약하는 함수
void reserveSeat() {
    int zone, row, col;

    // 어느 구역에 앉을지 먼저 물어봄
    cout << "어떤 구역을 예약 하시겠습니까?\n";
    cin >> zone;

    // 1~3 구역 밖의 값을 입력하면 그냥 돌아감
    if (zone < 1 || zone > 3) {
        cout << "예약가능한 구역이 아닙니다.\n";
        return;
    }

    // 몇 행 몇 열인지 입력받음
    cout << "몇 열, 몇번째 좌석을 예약하시겠습니까?\n";
    cin >> col >> row;  // 열 먼저, 행 나중에

    // 행은 1~4, 열은 1~6 안에 있어야 함
    if (row < 1 || row > 4 || col < 1 || col > 6) {
        cout << "예약가능한 좌석이 아닙니다.\n";
        return;
    }

    // 배열 인덱스는 0부터 시작하니까 1씩 빼줌
    int z = zone - 1;
    int r = row - 1;
    int c = col - 1;

    // 이선좌면 다른 자리 고르라고 함
    if (seat[z][r][c] == 1) {
        cout << "이미 예약되었습니다. 다른 좌석을 선택하세요\n";
        return;
    }

    // 여기까지 왔으면 예약 가능한 자리니까 1로 바꿔줌
    seat[z][r][c] = 1;
    cout << "예약되었습니다.\n";

    printSeats();
}

// 이미 예약된 좌석을 다른 자리로 바꾸는 함수
void changeSeat() {
    int changeCount;
    cout << "바꿀 좌석의 갯수를 입력하세요 : ";
    cin >> changeCount;

    // 바꿀 좌석 수만큼 반복
    for (int i = 0; i < changeCount; i++) {
        int curH, curN, curM, newH, newN, newM;

        // 제대로 된 입력이 들어올 때까지 계속 물어봄
        while (true) {
            cout << "현재 좌석과 바꿀 좌석을 입력하세요\n";
            cout << "현재 좌석(H구역, N열, M번째): ";
            cin >> curH >> curN >> curM;

            int cz = curH - 1, cc = curN - 1, cr = curM - 1;  // N이 열, M이 행

            // 아예 범위를 벗어난 경우
            if (cz < 0 || cz >= 3 || cr < 0 || cr >= 4 || cc < 0 || cc >= 6) {
                cout << "현재 좌석이 틀렸습니다. 다시 입력해주세요\n";
                continue;
            }

            // 예약 X 자리를 현재 좌석으로 입력한 경우
            if (seat[cz][cr][cc] != 1) {
                cout << "현재 예약되어 있는 좌석이 아닙니다. 다시 입력해주세요\n";
                continue;
            }

            cout << "변경 좌석(H구역, N열, M번째): ";
            cin >> newH >> newN >> newM;

            int nz = newH - 1, nc = newN - 1, nr = newM - 1;  // N이 열, M이 행

            // 변경하려는 좌석도 범위 안에 있어야 함
            if (nz < 0 || nz >= 3 || nr < 0 || nr >= 4 || nc < 0 || nc >= 6) {
                cout << "좌석 번호를 다시 입력해주세요\n";
                continue;
            }

            // 바꿀 자리가 지금이랑 똑같으면 의미가 없으니까 막음
            if (cz == nz && cr == nr && cc == nc) {
                cout << "똑같은 좌석 입니다. 다른 좌석을 선택하세요\n";
                continue;
            }

            // 바꾸려는 자리가 이선좌일경우
            if (seat[nz][nr][nc] == 1) {
                cout << "이미 예약되었습니다. 다른 좌석을 선택하세요\n";
                continue;
            }

            // 문제 없으면 기존 자리는 비우고 새 자리를 예약으로 바꿔줌
            seat[cz][cr][cc] = 0;
            seat[nz][nr][nc] = 1;
            cout << "변경되었습니다.\n";
            break;
        }
    }

    printSeats();
}

int main() {
    int choice;

    while (true) {
        cout << "**비행기 예약 시스템**\n";
        cout << "1.좌석 예약\n";
        cout << "2.좌석 변경\n";
        cout << "3.프로그램 종료\n";
        cout << "번호를 입력하세요 : ";
        cin >> choice;

        if (choice == 1) {
            reserveSeat();
        }
        else if (choice == 2) {
            changeSeat();
        }
        else if (choice == 3) {
            // 종료 직전에 성인, 유아 인원 입력받아서 총 금액 계산
            int adult, child;
            cout << "성인 (50000원): ";
            cin >> adult;
            adultCount += adult;

            cout << "유아 (40000원): ";
            cin >> child;
            childCount += child;

            int totalPrice = adultCount * 50000 + childCount * 40000;
            cout << "총 " << totalPrice << "원 입니다.\n";
            break;
        }
    }

    return 0;
}