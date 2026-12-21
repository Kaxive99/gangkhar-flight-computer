class PdController {

    public:
        explicit PdController(float kpValue, float kdValue) : kp(kpValue), kd(kdValue) {}

        float update(float setpointDeg, float measuredDeg, float dtSec) {
                error = setpointDeg - measuredDeg;
                if (startValue == false) {
                    prevError = error;
                    startValue = true;
                }
                derivative = (error - prevError) / dtSec;
                prevError = error;
                return kp * error + kd * derivative;

            }

    private:
        bool startValue = false;
        const float kp;
        const float kd;
        float error;
        float prevError = 0.0f;
        float derivative;
};