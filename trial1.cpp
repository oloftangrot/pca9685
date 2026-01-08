#include <iostream>
#include "PCA9685.h"

using namespace std;

int main( void ) {
  PCA9685 myDev; // Create object and setup.

//  myDev.setup();
  int result;

  result = myDev.getPWM(5);
  cout << "Result before: " << result << endl;

  myDev.setPWM( 5, 637 );
  result = myDev.getPWM(5);
  
  cout << "Result after: " << result << endl;
  
  for(;;);
  return 0;
}
