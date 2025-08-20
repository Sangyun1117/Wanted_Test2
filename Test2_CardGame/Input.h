#pragma once
#include <Windows.h>

class Input
{

	// 키입력 확인을 위한 구조체 선언.
	struct KeyState
	{
		// 현재 프레임에 키가 눌렸는지 여부.
		bool isKeyDown = false;

		// 이전 프레임에 키가 눌렸는지 여부.
		bool previouseKeyDown = false;
	};

public:
	Input() {};
	static Input& Get() {
		static Input instance; // 최초 호출 시 생성
		return instance;
	}

	// 키보드 클릭 확인 함수.
	bool GetKey(int keyCode);
	bool GetKeyDown(int keyCode);
	bool GetKeyUp(int keyCode);
	void ProcessInput();
	void SavePreviouseKeyStates();

private:
	static Input* instance;
	// 키 입력 정보 관리 변수.
	KeyState keyStates[256] = { };
};