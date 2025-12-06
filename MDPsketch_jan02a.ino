// Declare and initialize all variables
const int pressureSensorPin = A0; // Pressure sensor is connected to analog pin A0
const int solenoidPin = 9;        // Solenoid valve is connected to digital pin 9
boolean solenoidClosed = true;   // check whether the valve is closed

const int numReadings = 10; // Number of readings to include in the moving average
int readings[numReadings];   // Array to hold the pressure readings
int index = 0;              // Index of the current reading in the array
int sum = 0;               // Variable to store the sum of pressure values
float voltage;              // Variable to store the voltage
float pressureVal;            // Variable to convert pressure into PSI
int presssureRead = 0;            // Variable to store final gauge pressure
int comPressure;             //Variable to store Compressor Pressure
const int pressureStop = 60;        // stop pressure

// Define the states of the MDP
enum State {
  PRESSURE_ABOVE_STOP,
  PRESSURE_BELOW_STOP
};

// Define the actions of the MDP
enum Action {
  OPEN_VALVE,
  CLOSE_VALVE
};

// Declare MDP variables
double discount = 0.9;              // Discount factor
double valueFunction[2];            // Value function for each state
double qValues[2][2];               // Q values for each state-action pair
State currentState;                 // Current state of the MDP
Action currentAction;               // Current action taken in the MDP
double rewardVal;                      // Reward for the current state-action pair
State nextState;                    // Next state of the MDP
double value;                       // Value of the next state
double learningRate = 0.1;          // Learning rate for the value function update


void setup() {
  // put your setup code here, to run once:
  
  // set up pins instantiate variable if needed
  pinMode(solenoidPin,OUTPUT);
  pinMode(pressureSensorPin,INPUT);

  //Initialize serial communication  for debugging
  Serial.begin(9600);
}
void loop() {
  // read from analog pin for the pressure sensor value
  int pressure = analogRead(pressureSensorPin);

// convert analog reading to pressure
  float voltage = (5.0/1023.0)*pressure;                     //Convert the pressure reading to a voltage value
 
 // Convert the voltage to a pressure reading in PSI
  float pressureVal = 33.906 * voltage - 20.318;
  int pressureRead = int(pressureVal);

  // Add the pressure reading to the array
  readings[index] = pressureRead;

  // Increment the index
  index++;

  // Reset the index to 0 if it reaches the end of the array
  if(index >= numReadings){
    index = 0;
  }

  // Initialize the sum of the readings to 0
  sum = 0;

  // Iterate through the readings array
  for (int i = 0; i < numReadings; i++) {
    // Add the pressure reading to the sum
    sum += readings[i];
  }

  // Calculate the average pressure
  int avgPressure = sum / numReadings;

  // Calculate the compressor pressure
  comPressure = avgPressure + 8;

  // Determine the current state based on the pressure reading
  State currentState;
  if (pressureRead > pressureStop) {
    currentState = PRESSURE_ABOVE_STOP;
  } else {
    currentState = PRESSURE_BELOW_STOP;
  }

  // Determine the optimal action based on the current state
  Action action = policy(currentState);

  // Execute the action and update the solenoid valve
  if (action == OPEN_VALVE) {
    digitalWrite(solenoidPin, HIGH);
  } else {
    digitalWrite(solenoidPin, LOW);
  }

  // Transition to the next state
  State nextState = transition(currentState, action);

  // Calculate the reward for the current state and action
  double rewardVal = reward(currentState, action);

  // Update the value function using the Bellman equation
  double value = reward + discount * value(nextState);

  // Update the policy using the value function
  updatePolicy(currentState, value);
}




// Define the transition function of the MDP
State transition(State currentState, Action action) {
  // Read the current pressure
  int pressure = analogRead(pressureSensorPin);
  float voltage = (5.0/1023.0)*pressure;                     //Convert the pressure reading to a voltage value
  float pressureVal = 33.906 * voltage - 20.318;
  int pressureRead = int(pressureVal);

  // Determine the next state based on the current state and action
  State nextState;
  if (currentState == PRESSURE_ABOVE_STOP) {
    if (action == CLOSE_VALVE) {
      nextState = PRESSURE_BELOW_STOP;
    } else {
      nextState = PRESSURE_ABOVE_STOP;
    }
  } else {
    if (action == OPEN_VALVE) {
      nextState = PRESSURE_ABOVE_STOP;
    } else {
      nextState = PRESSURE_BELOW_STOP;
    }
  }

  return nextState;
}
// Define the reward function of the MDP
double reward(State currentState, Action action) {
  if (currentState == PRESSURE_ABOVE_STOP) {
    if (action == CLOSE_VALVE) {
      return 10;
    } else {
      return -10;
    }
  } else {
    if (action == OPEN_VALVE) {
      return -10;
    } else {
      return 10;
    }
  }
}

// Define the policy function of the MDP
Action policy(State currentState) {
  if (currentState == PRESSURE_ABOVE_STOP) {
    return CLOSE_VALVE;
  } else {
    return OPEN_VALVE;
  }
}

// Define the value function of the MDP
double value(  State state) {
  if (state == PRESSURE_ABOVE_STOP) {
    return valueFunction[0];
  } else {
    return valueFunction[1];
  }
}

// Define the updatePolicy function of the MDP
void updatePolicy(State currentState, double value) {
  if (currentState == PRESSURE_ABOVE_STOP) {
    valueFunction[0] = value;
  } else {
    valueFunction[1] = value;
  }
}
