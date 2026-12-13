const int ATOMIZER_1_PIN = 14;     // D14 / A0
const int ATOMIZER_2_PIN = 17;     // D17 / A3
const int DIRECTING_FAN_PIN = 9;   // D9
const int EXTRACTION_FAN_PIN = 15; // D15 / A1

const int ATOMIZER_ON  = LOW;
const int ATOMIZER_OFF = HIGH;

const int FAN_ON  = HIGH;
const int FAN_OFF = LOW;

// Durations in milliseconds
const unsigned long ATOMIZER_DURATION_MS = 3000;
const unsigned long EXTRACTION_DURATION_MS = 2000;

// Pin of the atomizer that is currently on (-1 = none)
int activeAtomizerPin = -1;
bool extractionFanActive = false;

unsigned long activationStartTime = 0;
unsigned long extractionStartTime = 0;


// Returns 1 or 2 for printing
int atomizerNumber(int pin)
{
    return (pin == ATOMIZER_2_PIN) ? 2 : 1;
}


// Turn the active atomizer and directing fan OFF
// Then start extraction fan
void turnAtomizerOff()
{
    digitalWrite(ATOMIZER_1_PIN, ATOMIZER_OFF);
    digitalWrite(ATOMIZER_2_PIN, ATOMIZER_OFF);
    digitalWrite(DIRECTING_FAN_PIN, FAN_OFF);

    if (activeAtomizerPin != -1)
    {
        int number = atomizerNumber(activeAtomizerPin);
        activeAtomizerPin = -1;

        // Start extraction fan
        digitalWrite(EXTRACTION_FAN_PIN, FAN_ON);
        extractionStartTime = millis();
        extractionFanActive = true;

        Serial.print("Atomizer ");
        Serial.print(number);
        Serial.println(" OFF");
        Serial.println("Directing fan OFF");
        Serial.println("Extraction fan ON - 2 seconds");
    }
}


// Turn the given atomizer and directing fan ON
void activateAtomizer(int pin)
{
    if (activeAtomizerPin != -1)
    {
        Serial.print("Atomizer ");
        Serial.print(atomizerNumber(activeAtomizerPin));
        Serial.println(" already active");
        return;
    }

    // Stop extraction fan if running
    digitalWrite(EXTRACTION_FAN_PIN, FAN_OFF);
    extractionFanActive = false;

    // Turn atomizer ON
    digitalWrite(pin, ATOMIZER_ON);

    // Turn directing fan ON simultaneously
    digitalWrite(DIRECTING_FAN_PIN, FAN_ON);

    activationStartTime = millis();
    activeAtomizerPin = pin;

    Serial.print("Atomizer ");
    Serial.print(atomizerNumber(pin));
    Serial.println(" ON - 3 seconds");
    Serial.println("Directing fan ON");
}


// Turn extraction fan OFF
void turnExtractionFanOff()
{
    digitalWrite(EXTRACTION_FAN_PIN, FAN_OFF);
    extractionFanActive = false;

    Serial.println("Extraction fan OFF");
}


void setup()
{
    // Initialize atomizer 1
    digitalWrite(ATOMIZER_1_PIN, ATOMIZER_OFF);
    pinMode(ATOMIZER_1_PIN, OUTPUT);
    digitalWrite(ATOMIZER_1_PIN, ATOMIZER_OFF);

    // Initialize atomizer 2
    digitalWrite(ATOMIZER_2_PIN, ATOMIZER_OFF);
    pinMode(ATOMIZER_2_PIN, OUTPUT);
    digitalWrite(ATOMIZER_2_PIN, ATOMIZER_OFF);

    // Initialize directing fan
    digitalWrite(DIRECTING_FAN_PIN, FAN_OFF);
    pinMode(DIRECTING_FAN_PIN, OUTPUT);
    digitalWrite(DIRECTING_FAN_PIN, FAN_OFF);

    // Initialize extraction fan
    digitalWrite(EXTRACTION_FAN_PIN, FAN_OFF);
    pinMode(EXTRACTION_FAN_PIN, OUTPUT);
    digitalWrite(EXTRACTION_FAN_PIN, FAN_OFF);

    Serial.begin(115200);

    Serial.println("Atomizer and fan controller ready");
    Serial.println("Send 1 = Activate atomizer 1 and directing fan");
    Serial.println("Send 2 = Activate atomizer 2 and directing fan");
    Serial.println("Send 0 = Stop atomizer and start extraction fan");
}


void loop()
{
    // Read serial commands
    while (Serial.available() > 0)
    {
        char command = Serial.read();

        if (command == '1')
        {
            activateAtomizer(ATOMIZER_1_PIN);
        }
        else if (command == '2')
        {
            activateAtomizer(ATOMIZER_2_PIN);
        }
        else if (command == '0')
        {
            turnAtomizerOff();
        }
    }

    // Automatically turn atomizer OFF after 3 seconds
    if (activeAtomizerPin != -1 &&
        millis() - activationStartTime >= ATOMIZER_DURATION_MS)
    {
        turnAtomizerOff();
    }

    // Automatically turn extraction fan OFF after 2 seconds
    if (extractionFanActive &&
        millis() - extractionStartTime >= EXTRACTION_DURATION_MS)
    {
        turnExtractionFanOff();
    }
}
