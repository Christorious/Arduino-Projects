
const int pressureSensorPin = A0; // Pressure sensor is connected to analog pin A0
const int solenoidPin = 9;        // Solenoid valve is connected to digital pin 9

const int numReadings = 10;       // Number of readings to include in the moving average
int readings[numReadings];        // Array to hold the pressure readings
int index = 0;                    // Index of the current reading in the array
int avgPressure = 0;               // Variable to store the average pressure
const int pressureStop = 60;      // Stop pressure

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
enum State currentState;                 // Current state of the MDP
enum Action currentAction;               // Current action taken in the MDP
double rewardVal;                      // Reward for the current state-action pair
enum State nextState;                    // Next state of the MDP
double value;                       // Value of the next state
double learningRate = 0.1;          // Learning rate for the value function update



Action * policy = new Action[2];

void setup() {
    pinMode(solenoidPin, OUTPUT);
    pinMode(pressureSensorPin, INPUT);
    Serial.begin(9600);

    //Initialize Q-values to 0
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            qValues[i][j] = 0;
        }
    }

    //Initialize the value function
    for (int i = 0; i < 2; i++) {
        valueFunction[i] = 0;
    }
}

void loop() {
    // read from analog pin for the pressure sensor value
    int pressure = analogRead(pressureSensorPin);

    // convert analog reading to pressure
    float voltage = (5.0/1023.0)*pressure;  //Convert the pressure reading to a voltage value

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
    int sum = 0;

     // Iterate through the readings array
    for (int i = 0; i < numReadings; i++) {
        // Add the pressure reading to the sum
        sum += readings[i];
    }

    // Calculate the average pressure
    avgPressure = sum / numReadings;

    // Determine the current state based on the pressure reading
    enum State currentState ;
    if (avgPressure > pressureStop) {
        currentState = PRESSURE_ABOVE_STOP;
    } else {
        currentState = PRESSURE_BELOW_STOP;
    }

    // Determine the action with the highest Q-value for the current state
    currentAction = getOptimalAction(currentState);

    // Execute the action and update the solenoid valve
    if (currentAction == OPEN_VALVE) {
        digitalWrite(solenoidPin, HIGH);
    } else {
        digitalWrite(solenoidPin, LOW);
    }

    // Transition to the next state
    nextState = transition(currentState, currentAction);

    // Calculate the reward for the current state and action
    double rewardVal = reward(currentState, currentAction);

     // Update the Q-values using the Q-learning algorithm
         qValues[currentState][currentAction] = qValues[currentState][currentAction] + learningRate * (rewardVal + discount * max(qValues[nextState][0], qValues[nextState][1]) - qValues[currentState][currentAction]);

    //Update the value function
    valueFunction[currentState] = max(qValues[currentState][0], qValues[currentState][1]);

    // Update the policy using the Q-values
    updatePolicy();
   // policy[currentState] = currentAction;

    //wait for a bit 
    delay(100);

}

State transition(State currentState, Action currentAction){
    // Determine the next state based on the current state and action
    if (currentState == PRESSURE_ABOVE_STOP) {
        if (currentAction == OPEN_VALVE) {
            return PRESSURE_BELOW_STOP;
        } else {
            return PRESSURE_ABOVE_STOP;
        }
    } else {
        if (currentAction == OPEN_VALVE) {
            return PRESSURE_ABOVE_STOP;
        } else {
            return PRESSURE_BELOW_STOP;
        }
    }
}


double reward(State currentState, Action action) {
    if (currentState == PRESSURE_ABOVE_STOP) {
        if (action == CLOSE_VALVE) {
            return -1.0; // penalty for closing valve when pressure is above stop
        } else {
            return 1.0;  // reward for keeping valve open when pressure is above stop
        }
    } else if (currentState == PRESSURE_BELOW_STOP) {
        if (action == OPEN_VALVE) {
            return -1.0; // penalty for opening valve when pressure is below stop
        } else {
            return 5.0;  // reward for keeping valve closed when pressure is below stop
        }
    }
    // return 0 if the state is not recognized
    return 0.0;
}


//Function to determine the optimal action for a given state
Action getOptimalAction(State state) {
    if (qValues[currentState][OPEN_VALVE] > qValues[currentState][CLOSE_VALVE]) {
        return OPEN_VALVE;
    } else {
        return CLOSE_VALVE;
    }
}


//Function to update the policy based on the Q-values
void updatePolicy() {
    for (int i = 0; i < 2; i++) {
        if (qValues[i][OPEN_VALVE] > qValues[i][CLOSE_VALVE]) {
            policy[i] = OPEN_VALVE;
        } else {
            policy[i] = CLOSE_VALVE;
        }
    }
}
