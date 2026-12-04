#include <stdio.h>
#include <math.h>

// #define dbg(x) std::cout << #x << " = " << x << " ";

const float CF = 3.14159265 / 180;  // this is as good as float can be
const short MAX_SERVO_ANGLE = 45;
const short SIGNAL_THRESHOLD = 128;  // 0 - 255
const short L = 11;                  // Shaft to shaft length from front to back in cm
const short W = 15;                  // Shaft to shaft width from left to right in cm
const short DEL = 0;  // Distance between axes of universal joint and tyre

short servo_angle, status = 0, speed = -100, angle = 25;
float r1, r2, rr, lsig, rsig;
bool state = true;

float _sin(float deg) { return std::sin(deg * CF); }
float _cos(float deg) { return std::cos(deg * CF); }
float _tan(float deg) { return std::tan(deg * CF); }
float _asin(float val) { return std::asin(val) / CF; }
float _sqrt(float val) { return std::sqrt(val); }
short sgn(short val) { return ((val > 0) ? 1 : -1); }

short clamp_angle(short angle) {
    return ((abs(angle) <= MAX_SERVO_ANGLE)
                ? angle
                : ((angle < 0) ? -MAX_SERVO_ANGLE : MAX_SERVO_ANGLE));
}

float scale_speed(float speed) { return ((speed / 100.0) * 255); }

short convert_to_servo_angle(short angle) { return 90 - clamp_angle(angle); }

// sets the radii of the path left and right wheels will follow
void set_radii(float* const r1, float* const r2, float* const rr) {
    float r3 = (L / _tan(angle)) - (float(W) / 2);
    *r1 = sqrt(L * L + r3 * r3);
    *r2 = sqrt(L * L + (r3 + W) * (r3 + W));
    *rr = L / _sin(angle);
    // cout << "set_radii -> ";
    dbg(r3);
    dbg(r2);
    dbg(r1);
    dbg(rr);
    // cout << endl;
}

// sets the signals of the left and right motors
void set_signals(float* const r1, float* const r2, float* const rr, float* const lsig,
                 float* const rsig, const short* const _angle) {
    float alpha = _asin(W * _sin(*_angle) / (2 * *r2));
    float beta = _asin(W * _sin(*_angle) / (2 * *r1));
    float vr = (*lsig * *rr * _cos(alpha)) / *r2;
    *rsig = (*r1 * vr) / (*rr * _cos(beta));
    // cout << "set_signals -> ";
    dbg(angle * CF);
    dbg(alpha * CF);
    dbg(beta * CF);
    dbg(vr);
    dbg(rsig);
    // cout << endl;
}

// corrects for axis of tyres and universal joint being different
void correct_radii(float* const r1, float* const r2) {
    *r1 -= DEL * _cos(_asin(W * _sin(angle) / (2 * *r1)));
    *r2 += DEL * _cos(_asin(W * _sin(angle) / (2 * *r2)));
    // cout << "correct_radii -> ";
    dbg(r2);
    dbg(r1);
    // cout << endl;
}

// used when steering angle greater than maximum set axle steering angle
void set_signals_diff_steering(float* const rsig) {
    *rsig *= 2 - angle / MAX_SERVO_ANGLE;
    // cout << "set_signals_diff_steering -> ";
    dbg(rsig);
    // cout << endl;
}

void setup() {
    // calculate base signal
    servo_angle = convert_to_servo_angle(angle);
    lsig = scale_speed(speed);

    // convert to absolute values
    short speed_sgn = sgn(speed);
    short angle_sgn = sgn(angle);
    lsig *= speed_sgn;
    angle *= angle_sgn;

    // perform calculations
    set_radii(&r1, &r2, &rr);
    correct_radii(&r1, &r2);
    set_signals(&r1, &r2, &rr, &lsig, &rsig, &angle);

    if (angle > MAX_SERVO_ANGLE) {
        set_signals(&r1, &r2, &rr, &lsig, &rsig, &MAX_SERVO_ANGLE);
        set_signals_diff_steering(&rsig);
    }

    // reconvert to actual values
    lsig *= speed_sgn;
    rsig *= speed_sgn;
    angle *= angle_sgn;
    if (angle_sgn == -1) {
        short tmp = lsig;
        lsig = rsig;
        rsig = tmp;
    }

    lsig *= 100 / 255.0;
    rsig *= 100 / 255.0;

    dbg(speed);
    dbg(lsig);
    dbg(rsig);
    dbg(angle);
    dbg(servo_angle);
}

int main() {
    setup();
    // cout << endl;
}
