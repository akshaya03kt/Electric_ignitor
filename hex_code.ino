/*first collect the hex codes of each and every button that you want to use.
Note it down somewhere to use this to paste it on the main arduino code. 

WARNING :- Do not add this code with main code because this is only meant for hex code collection.
*/
#include <IRremote.h>   

int RECV_PIN = 11;   // Pin where IR receiver OUT is connected
IRrecv irrecv(RECV_PIN);
decode_results results;

void setup() {
  Serial.begin(9600);
  irrecv.enableIRIn(); // Start the receiver
}

void loop() {
  if (irrecv.decode(&results)) {
    Serial.print("HEX code: 0x");
    Serial.println(results.value, HEX); // Print the HEX code
    irrecv.resume(); // Receive the next value
  }
}
