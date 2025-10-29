#pragma once
enum class FunctionType {
	LINEAR = 0,
	EASEIN = 1,
	EASEOUT = 2,
	EASEINOUT = 3, 
	CONSTANT = 4
};

template <typename T>
class Moving {
public:
	Moving(T start, T end, unsigned int length, FunctionType ftype);
	~Moving();

	void play();
	void stop();

	bool hasEnded() const;
	bool hasStarted() const;

	void changeLength(unsigned int length);

	/*unsigned int currentTime() {
		return _currentTime;
	}*/

	T operator*();
private:
	T _start;
	T _end;

	unsigned int _currentTime;
	unsigned int _length;
	bool _started;

	bool _hasEnded;

	FunctionType _ftype;
};