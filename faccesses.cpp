#include <fcntl.h>    // open
#include <unistd.h>   // write, close
#include <iostream>   // cerr
#include <stdlib.h>   // atoi
#include <sys/time.h> // gettimeofday

#define NCHARS    26
#define FILEBLOCK 4096

using namespace std;

int filewrite( const char* filename, int nblocks, char* block ) {
  // YOU IMPLEMENT!!

  // open a file for writing.
  int fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
  if(fd == -1) {  // if failure opening the file
    cerr << "error opening file in filewrite\n";
    return -1;
  }

  // start timer
  struct timeval start_time, end_time;
  gettimeofday(&start_time, NULL);

  // repetitively write n times, (nblocks) of block (4096B)
  for(int i = 0; i < nblocks; i++) {
    write(fd, block, FILEBLOCK);
  }

  close( fd ); // flush all in-cache data to disk  

  // stop timer
  gettimeofday( &end_time, NULL );
  time_t elapsed_time = ( end_time.tv_sec - start_time.tv_sec ) * 1000000 + ( end_time.tv_usec - start_time.tv_usec );
  cerr << "nblocks = " << nblocks << ", total time = " <<  elapsed_time << ", time / block = "<< elapsed_time / nblocks << endl;
  
  return 0;
}

int fileread( const char* filename, int nblocks, char* block ) {
  // YOU IMPLEMENT!!

  // open a file for reading.
  int fd = open(filename, O_RDONLY);
  if(fd == -1) {  // if failure opening the file
    cerr << "error opening file in filewrite\n";
    return -1;
  }

  // start timer
  struct timeval start_time, end_time;
  gettimeofday(&start_time, NULL);

  // repetitively read n times, (nblocks) of block (4096B)
  for(int i = 0; i < nblocks; i++) {
    read(fd, block, FILEBLOCK);
  }

  // stop timer
  gettimeofday( &end_time, NULL );
  time_t elapsed_time = ( end_time.tv_sec - start_time.tv_sec ) * 1000000 + ( end_time.tv_usec - start_time.tv_usec );
  cerr << "nblocks = " << nblocks << ", total time = " <<  elapsed_time << ", time / block = "<< elapsed_time / nblocks << endl;

  close( fd ); // read closes after the timer stops as there are no data remained in cache.
  
  return 0;
}

// returns the name of a file that includes i blocks.
string filename( int i ){
  string num = to_string( i );
  string filename_str = "f_" + num + ".txt";
  return filename_str;
}

int main( int argc, char* argv[] ) {

  // initialize block
  char block[FILEBLOCK];
  for ( int i = 0; i < FILEBLOCK; i++ )
    block[i] = 'a' + ( i % NCHARS );

  cout << "writing to direct blocks ********************************************" << endl;
  filewrite( filename( 1 ).c_str(), 1, block );
  filewrite( filename( 12 ).c_str(), 12, block );

  cout << "writing to 1st indirect blocks **************************************" << endl;
  // filewrite all the way to the 1st block of the 1st indirect blocks
  filewrite(filename(13).c_str(), 13, block);
  // filewrite all the way to the last block of the 1st indirect blocks
  filewrite(filename(1036).c_str(), 1036, block);

  cout << "writing to the 2ndary indirect blocks *******************************" << endl;
  // filewrite all the way to the 1st block of the secondary indirect blocks
  filewrite(filename(1037).c_str(), 1037, block);
  // filewrite all the way to the last block of the secondary indirect blocks
  filewrite(filename(1049612).c_str(), 1049612, block);
  
  cout << "writing to the 3tiary indirect blocks *******************************" << endl;
  // filewrite all the way to the 1st block of the tartiary indirect blocks
  filewrite(filename(1049613).c_str(), 1049613, block);

  cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;

  cout << "reading to direct blocks ********************************************" << endl;
  fileread( filename( 1 ).c_str(), 1, block );
  fileread( filename( 12 ).c_str(), 12, block );  

  cout << "reading to 1st indirect blocks **************************************" << endl;
  // fileread all the way to the 1st block of the 1st indirect blocks
  fileread(filename(13).c_str(), 13, block);
  // fileread all the way to the last block of the 1st indirect blocks
  fileread(filename(1036).c_str(), 1036, block);

  cout << "reading to the 2ndary indirect blocks *******************************" << endl;
  // fileread all the way to the 1st block of the secondary indirect blocks
  fileread(filename(1037).c_str(), 1037, block);
  // fileread all the way to the last block of the secondary indirect blocks
  fileread(filename(1049612).c_str(), 1049612, block);

  cout << "reading to the 3tiary indirect blocks *******************************" << endl;
  // fileread all the way to the 1st block of the tartiary indirect blocks
  fileread(filename(1049613).c_str(), 1049613, block);
}
