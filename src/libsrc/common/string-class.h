#ifndef STRING_CLASS_H 
#define STRING_CLASS_H
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>


class EXPORT StringImpl 
{
public:
	int isNull();
	int getLength();
	char* getPtr();
	StringImpl* clone(StringImpl*);

	StringImpl()
	{
		str = new char[1];
		*str = '\0';
		length = 0;
	}

	StringImpl(const char* _str)
	{
		if(_str == NULL) {
			str = new char[1];
			str[0] = '\0';
			length = 0;
		}
		else {
			length = strlen(_str);
			str = new char[length + 1];
			strncpy_s(str, length + 1, _str, length);
			str[length] = '\0';
			this->length = length;
		}
	}

	StringImpl(const StringImpl& _str)
	{
		if(_str.str != NULL && _str.length > 0)
		{
			str = new char[_str.length + 1];
			strncpy_s(str, _str.length + 1, _str.str, _str.length);
			str[_str.length] = '\0';
			length = _str.length;
		}
		else
		{
			str = new char[1];
			str[0] = '\0';
			length = 0;
		}
	}

	~StringImpl()
	{
		if(str != NULL)
			delete []str;
		str = NULL;
		length = -1;
	}
private:
	char *str;
	int length;
};

class EXPORT String 
{
public:
	inline int getLength() { return _str->getLength();}
	int isNull();
	String& operator=(const char* src);
	String& operator=(const String& src);
	String& operator+(const char* src);
	String& operator+(const String& src);
	void toUpper();
	void toLower();
//	static Array < String > & prepareStringArray(const char *str, ...);

	String()
	{
		_str = new StringImpl();

		//length = -1;
	}

	String(const char* str)
		//:_str(str)
	{
		_str = new StringImpl(str);
	}

	String(const String& str) 
	{
		_str = new StringImpl(str._str->getPtr());
	}

	char* str()
	{
		return _str->getPtr();
	}

	~String()
	{
		if(_str != NULL)
			delete _str;
		_str = NULL;
	}

private:
	StringImpl *_str;
};
#endif
