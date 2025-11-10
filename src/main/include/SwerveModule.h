#pragma once

#include <units/angle.h>
#include <units/angular_velocity.h>
#include <frc/geometry/Translation2d.h>

#include <ctre/phoenix6/CANcoder.hpp>
#include <ctre/phoenix6/TalonFX.hpp>
#include <ctre/phoenix6/StatusSignal.hpp>
#include <ctre/phoenix6/controls/PositionTorqueCurrentFOC.hpp>
#include <ctre/phoenix6/controls/VelocityVoltage.hpp>

#include "Constants.h"

struct SwerveModuleConstants {
    const int encoderId;
    const int steerMotorId;
    const int driveMotorId;
    const frc::Translation2d location;
    const units::turn_t angleOffset;
};

class SwerveModule {
public:
    SwerveModule(SwerveModuleConstants constants);
    void configure();
    void read();
    void write();

    units::turn_t angle;
    units::turn_t position;

    units::turn_t wantedAngle;
    units::turns_per_second_t wantedSpeed;
private:
    SwerveModuleConstants* constants;

    // hardware
    ctre::phoenix6::hardware::CANcoder* encoder;
    ctre::phoenix6::hardware::TalonFX* steerMotor;
    ctre::phoenix6::hardware::TalonFX* driveMotor;

    // status signals
    ctre::phoenix6::StatusSignal<units::angle::turn_t>* steerPosition;
    ctre::phoenix6::StatusSignal<units::angle::turn_t>* drivePosition;

    // control requests
    ctre::phoenix6::controls::PositionTorqueCurrentFOC* steerTorqueControl;
    ctre::phoenix6::controls::VelocityVoltage* driveVoltageControl;
};