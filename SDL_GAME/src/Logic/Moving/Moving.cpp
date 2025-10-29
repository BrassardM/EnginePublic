#include "Moving.h"
#pragma once
template<typename T>
Moving<T>::Moving(T start, T end, unsigned int length, FunctionType ftype) : _start(start), _end(end), _length(length),_ftype(ftype), _currentTime(0), _started(false), _hasEnded(false)
{
}

template<typename T>
Moving<T>::~Moving()
{
}

template<typename T>
void Moving<T>::play()
{
	_hasEnded = false;
	_currentTime = 0;
	_started = true;
}

template<typename T>
void Moving<T>::stop()
{
	_hasEnded = false;
	_currentTime = 0;
	_started = false;
}

template<typename T>
bool Moving<T>::hasEnded() const
{
	return _hasEnded;
}

template<typename T>
bool Moving<T>::hasStarted() const
{
	return _started;
}

template<typename T>
void Moving<T>::changeLength(unsigned int length)
{
	_length = length;
}

template<typename T>
T Moving<T>::operator*()
{
	if (_started == false) {
		return _start;
	}
	else {
		if (_hasEnded) {
			return _end;
		}
		else {
			float p = ((float)_currentTime) / ((float)_length);
			float mult{};
			switch (_ftype) {
			case FunctionType::LINEAR: 
				mult = p;
				break;
			case FunctionType::EASEIN:
				mult = p * p * p * p * p;
				break;
			case FunctionType::EASEOUT:
			{
				float a = p - 1.0f;
				mult = 1 + (a * a * a * a * a);
			}
				break;
			case FunctionType::EASEINOUT:
				if (p < 0.5f) {
					mult = 16.0f * (p * p * p * p * p);
				}
				else {
					float a = p - 1.0f;
					mult = 1.0f + 16.0f * (a * a * a * a * a);
				}
				break;
			case FunctionType::CONSTANT:
				if (_currentTime == _length) {
					mult = 1.0f;
				}
				else {
					mult = 0.0f;
				}
				break;
			}
			_currentTime++;
			if (_currentTime >= _length) {
				_hasEnded = true;
			}
			return (T) (mult * _end + (1.0f - mult) * _start);
		}
	}
}
