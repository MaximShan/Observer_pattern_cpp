#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include <Windows.h>

using namespace std;

class AbsObserver {
public:
    virtual void onWarning(const string& message) = 0;
    virtual void onError(const string& message) = 0;
    virtual void onFatalError(const string& message) = 0;
    virtual ~AbsObserver() = default;
};

class Observed {
    vector<AbsObserver*> _observers;
public:
    void add_observer(AbsObserver* obs) {
        _observers.push_back(obs);
    }

    void del_observer(AbsObserver* obs) {
        auto it = remove(_observers.begin(), _observers.end(), obs);
        _observers.erase(it, _observers.end());
    }

    void warning(const string& message) const {
        for (auto obs : _observers) {
            obs->onWarning(message);
        }
    }

    void error(const string& message) const {
        for (auto obs : _observers) {
            obs->onError(message);
        }
    }

    void fatalError(const string& message) const {
        for (auto obs : _observers) {
            obs->onFatalError(message);
        }
    }
};

class Warning : public AbsObserver {
public:
    void onWarning(const string& message) override {
        cout << "Предупреждение: " << message << endl;
    }

    void onError(const string& message) override {}
    void onFatalError(const string& message) override {}
};

class Error : public AbsObserver {
    ofstream file;
public:
    void onError(const string& message) override {
        file.open("error.txt", ios::trunc);
        file << "Ошибка: " << message << endl;
        file.close();
    }

    void onWarning(const string& message) override {}
    void onFatalError(const string& message) override {}
};

class FatalError : public AbsObserver {
    ofstream file;
public:
    void onFatalError(const string& message) override {
        cout << "Фатальная ошибка: " << message << endl;
        file.open("fatal_error.txt", ios::trunc);
        file << "Фатальная ошибка: " << message << endl;
        file.close();
    }

    void onWarning(const string& message) override {}
    void onError(const string& message) override {}
};

int main() {

    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    Observed Ob;
    Warning W;
    Error E;
    FatalError F;

    Ob.add_observer(&W);
    Ob.add_observer(&E);
    Ob.add_observer(&F);

    Ob.warning("Это предупреждение");
    Ob.error("Это ошибка");
    Ob.fatalError("Это фатальная ошибка");

    return 0;
}