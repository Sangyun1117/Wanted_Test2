//## 카드 게임 인벤토리 목록 뷰어 시스템 개발
//
//### 요구 사항
//
//- Vector(동적 배열) 직접 구현 : 카드 정보를 저장할 동적 배열을 직접 작성
//- 카드 구조를 저장할 클래스 설계 : 제공되는 CSV에서 카드의 속성을 저장할 수 있도록 클래스 설계
//- 파일 입력 처리 : 카드 정보를 담고 있는 CSV 파일에서 정보를 읽어오기
//- 동작
//- CSV 파일에서 카드 정보를 읽어 Info 동적 배열에 저장
//- 첫 번째 목록부터 카드 정보를 보여주기
//- 오른쪽 방향 키를 누르면 다음 카드 정보로 넘어가기
//- 왼쪽 방향 키를 누르면 이전 카드 정보로 넘어가기
//- 왼쪽 / 오른쪽 방향 키를 누를 때 각 리스트 끝에 도달해도 이동이 반복되도록 구현
//- 예
//- 인덱스 0번에서 왼쪽 방향 키를 누르면 배열의 끝으로 이동하도록
//- 배열의 끝에서 오른쪽 방향 키를 누르면 배열의 첫 번째로 이동하도록
//- 카드 정보(CSV)
//- 아래 csv 텍스트를 파일로 저장하고 프로젝트에 활용
#include <iostream>
#include "MyVector.h"
#include <vector>
#include "Input.h"
#include <cstdlib>

#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>
struct Card {
	int id;
	std::string name;
	std::string type;
	int cost;
	int rarity;
};

void PrintCard(Card card) {
	std::cout << "방향키로 카드 정보 넘기기, esc 종료\n";
	std::cout << "id:" << card.id << "\n";
	std::cout << "name:" << card.name << "\n";
	std::cout << "type:" << card.type << "\n";
	std::cout << "cost:" << card.cost << "\n";
	std::cout << "rarity:" << card.rarity << "\n";
}

int main() {
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

	MyVector<Card>cards;

	char buffer[256];
	FILE* file = nullptr;
	fopen_s(&file,"../Data/card_info.txt", "rt"); //파일 읽기
	if (file == nullptr) {
		std::cout << "파일읽기 실패";
		return 0;
	}

	bool headerCheck = false;

	while (true){
		if (fgets(buffer, 256, file) == nullptr)
			break;
		if (!headerCheck) {
			headerCheck = true;
			continue;
		}

		Card newCard;
		char* context = nullptr;
		char* token = strtok_s(buffer, ",", &context);

		if (token) newCard.id = atoi(token);
		else continue;

		token = strtok_s(NULL, ",", &context);
		if (token) newCard.name = token;
		else continue;

		token = strtok_s(NULL, ",", &context);
		if (token) newCard.type = token;
		else continue;

		token = strtok_s(NULL, ",", &context);
		if (token) newCard.cost = atoi(token);
		else continue;

		token = strtok_s(NULL, ",", &context);
		if (token) newCard.rarity = atoi(token);
		else continue;

		cards.push_back(newCard);

	}
	fclose(file);

	int cardIdx = 0;
	PrintCard(cards[cardIdx]);
	while (true) {
		Sleep(10); // 10ms 대기
		Input::Get().ProcessInput();
		if (Input::Get().GetKeyDown(VK_LEFT)) {
			system("cls");
			if (cardIdx == 0) cardIdx = cards.GetSize() - 1;
			else --cardIdx;
			PrintCard(cards[cardIdx]);
		}
		if (Input::Get().GetKeyDown(VK_RIGHT)) {
			system("cls");
			cardIdx = (cardIdx + 1) % cards.GetSize();
			PrintCard(cards[cardIdx]);
		}
		if (Input::Get().GetKeyDown(VK_ESCAPE)) {
			std::cout << "종료합니다\n";
			break;
		}
		Input::Get().SavePreviouseKeyStates();
	}
}