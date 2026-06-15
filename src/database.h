#ifndef DATABASE_H
#define DATABASE_H

#include <Arduino.h>

class database {
  private:
    String webappUrl;

  public:
    database(String url);
    bool kirimAbsensi(String uid);
};

#endif