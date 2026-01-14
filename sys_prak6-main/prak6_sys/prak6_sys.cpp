#include <iostream>
#include <vector>

using namespace std;

struct EventSystem {
	void (*handles[100])(const string&);
	int count = 0;
};

void registerHandler(EventSystem& system, void(*handler)(const string&)) {
	if (system.count < 100) {
		system.handles[system.count] = handler;
		system.count++;
	}
	else {
		return;
	}
}

void triggerEvent(const EventSystem& system, const string& message) {
	for (int i = 0; i < system.count; i++) {
		system.handles[i](message);
	}
}

void onUserLogin(const string& message) {
	cout << "Пользователь вошел в систему" << endl;
}
void onUserLogout(const string& message) {
	cout << "Пользователь вышел из системы" << endl;
}
void onError(const string& message) {
	cout << "Произошла ошибка!" << endl;
}
int main()
{
	setlocale(LC_ALL, "Russian");

	EventSystem a;

	registerHandler(a, onUserLogin);
	registerHandler(a, onUserLogout);
	registerHandler(a, onError);

	triggerEvent(a, "empty");

	return 0;
}

