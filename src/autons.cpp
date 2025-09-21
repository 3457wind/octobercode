#include "main.h"
#include "config.hpp"
#include "lemlib/api.hpp"
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pros/llemu.hpp"
#include "pros/apix.h"
#include "robodash/apix.h"
#include "pros/adi.hpp"
void test()
{
    chassis.setPose(0,0,0);
    pros::delay(10);
    chassis.moveToPoint(0,24,500000000000000);
}
void turnleft()
{
}