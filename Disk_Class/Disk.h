#ifndef LITEBASE_H
#define LITEBASE_H
class Disk {
 public:
  Disk();
  ~Disk();
  static int readBlock(unsigned char *block, int blockNum);
  static int writeBlock(unsigned char *block, int blockNum);
};
#endif  // LITEBASE_H