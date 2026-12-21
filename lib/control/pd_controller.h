class PdController {

    public:
        explicit PdController(float kpValue, float kdValue) : kp(kpValue), kd(kdValue) {}

    private:
        const float dtSec = 0.01f;
        const float kp;
        const float kd;
        float error;
        float prevError = 0.0f;
        float derivative;


    float update(float setpointDeg, float measuredDeg) {

        error = setpointDeg - measuredDeg;
        derivative = (error - prevError) / dtSec;
        prevError = error;
        return kp * error + kd * derivative;

    }
};