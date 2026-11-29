#ifndef TEST_STREAM_H
#define TEST_STREAM_H

#include <iostream>

// Небольшой буфер для проверки ввода и вывода без <sstream>.
class TestStreamBuffer : public std::streambuf
{
  char data[128]{};

public:
  TestStreamBuffer()
  {
    setp(data, data + sizeof(data) - 1);
  }

  void rewind()
  {
    setg(data, data, pptr());
  }

  const char* text() const
  {
    return data;
  }
};

#endif
