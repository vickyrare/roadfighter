#include "string-class.h"

int StringImpl::isNull()
{
	if(str == NULL)
		return 1;
	else
		return 0;
}

int StringImpl::getLength()
{
	return length;
}

char* StringImpl::getPtr()
{
	return str;
}

StringImpl* StringImpl::clone(StringImpl* src)
{
	if (src == NULL) return NULL;
	StringImpl* result = new StringImpl();
	if(src->str != NULL && src->length > 0) {
		delete [] result->str;
		result->str = new char[src->length + 1];
		strncpy_s(result->str, src->length + 1, src->str, src->length);
		result->str[src->length] = '\0';
		result->length = src->length;
	}
	return result;
}

int String::isNull()
{
	return _str->isNull() ? 1 : 0;
}

String& String::operator=(const char* src)
{
	StringImpl* newImpl = new StringImpl(src);
	if(_str != NULL) {
		delete _str;
	}
	_str = newImpl;
	return *this;
}

String& String::operator=(const String& src)
{
	if (this == &src) return *this;

	StringImpl* newImpl = new StringImpl(src._str->getPtr());
	if(_str != NULL) {
		delete _str;
	}
	_str = newImpl;
	return *this;
}

String& String::operator+(const char* src)
{
	size_t currentLen = _str->getLength();
	size_t srcLen = (src != NULL) ? strlen(src) : 0;
	size_t newLen = currentLen + srcLen;

	char* tmp = new char[newLen + 1];
	strncpy_s(tmp, newLen + 1, _str->getPtr(), currentLen);
	strncat_s(tmp, newLen + 1, src, srcLen);
	tmp[newLen] = '\0';

	delete _str;
	_str = new StringImpl(tmp);
	delete []tmp;

	return *this;
}

String& String::operator+(const String& src)
{
	if(!_str->isNull() && !src._str->isNull())
		{
			size_t currentLen = _str->getLength();
			size_t srcLen = src._str->getLength();
			size_t newLen = currentLen + srcLen;

			char *tmp =new char[newLen + 1];
			strncpy_s(tmp, newLen + 1, _str->getPtr(), currentLen);
			strncat_s(tmp, newLen + 1, src._str->getPtr(), srcLen);
			tmp[newLen] = '\0';

			delete _str;
			_str = new StringImpl(tmp);
			delete []tmp;
			
		}
		return *this;
}

void String::toLower()
{
	char *dst = _str->getPtr();
	
	while(*dst) {
		*dst = tolower(*dst);
		dst++;
	}
}

void String::toUpper()
{
	char *dst = _str->getPtr();
	while(*dst) {
		*dst = toupper(*dst);
		 dst++;
	}
}

/*Array < String > &String::prepareStringArray(const char *str, ...)
{
	Array < String> result;
	va_list args;
	va_start(args,str);
	//	result.init(2);
		for(int i = 0;i < 1;i++) {
			char *tmp = va_arg (args,char *);
			result[i] = tmp;//va_arg (args,char*);
		}
	va_end(args);
	Array < String > & ret = result; 
	return result;
}
*/


