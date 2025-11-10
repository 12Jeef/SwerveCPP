#include "SwerveModule.h"

SwerveModule::SwerveModule(SwerveModuleConstants theConstants) {
    constants = &theConstants;

    encoder = new ctre::phoenix6::hardware::CANcoder(constants->encoderId, BUS);
    steerMotor = new ctre::phoenix6::hardware::TalonFX(constants->steerMotorId, BUS);
    driveMotor = new ctre::phoenix6::hardware::TalonFX(constants->driveMotorId, BUS);

    steerPosition = &steerMotor->GetPosition();
    drivePosition = &driveMotor->GetPosition();

    steerTorqueControl = new ctre::phoenix6::controls::PositionTorqueCurrentFOC(0_tr);
    driveVoltageControl = new ctre::phoenix6::controls::VelocityVoltage(0_tps);
};

void SwerveModule::configure() {
    ctre::phoenix6::configs::CANcoderConfiguration encoderConfig{};
    encoderConfig.MagnetSensor.MagnetOffset = constants->angleOffset;
    encoder->GetConfigurator().Apply(encoderConfig);

    ctre::phoenix6::configs::TalonFXConfiguration steerConfig{};
    steerConfig.Slot0.kP = STEER_KP;
    steerConfig.Slot0.kI = STEER_KI;
    steerConfig.Slot0.kD = STEER_KD;
    steerConfig.Slot0.kV = STEER_KV;
    steerConfig.Slot0.kS = STEER_KS;
    steerConfig.MotorOutput.NeutralMode = ctre::phoenix6::signals::NeutralModeValue::Brake;
    steerConfig.MotorOutput.Inverted = ctre::phoenix6::signals::InvertedValue::Clockwise_Positive;
    steerConfig.CurrentLimits.SupplyCurrentLimit = 120_A;
    steerConfig.CurrentLimits.SupplyCurrentLowerLimit = 120_A;
    steerConfig.CurrentLimits.SupplyCurrentLowerTime = 0_s;
    steerConfig.CurrentLimits.SupplyCurrentLimitEnable = true;
    steerConfig.CurrentLimits.StatorCurrentLimit = 120_A;
    steerConfig.CurrentLimits.StatorCurrentLimitEnable = true;
    steerConfig.Feedback.FeedbackSensorSource = ctre::phoenix6::signals::FeedbackSensorSourceValue::FusedCANcoder;
    steerConfig.Feedback.FeedbackRemoteSensorID = constants->encoderId;
    steerConfig.Feedback.RotorToSensorRatio = STEER_GEAR_RATIO;
    steerConfig.ClosedLoopGeneral.ContinuousWrap = true;
    steerMotor->GetConfigurator().Apply(steerConfig);

    ctre::phoenix6::configs::TalonFXConfiguration driveConfig{};
    driveConfig.Slot0.kP = DRIVE_KP;
    driveConfig.Slot0.kI = DRIVE_KI;
    driveConfig.Slot0.kD = DRIVE_KD;
    driveConfig.Slot0.kS = DRIVE_KS;
    driveConfig.Slot0.kV = DRIVE_KV;
    driveConfig.Slot0.kA = DRIVE_KA;
    driveConfig.MotorOutput.NeutralMode = ctre::phoenix6::signals::NeutralModeValue::Brake;
    driveConfig.MotorOutput.Inverted = ctre::phoenix6::signals::InvertedValue::CounterClockwise_Positive;
    driveConfig.CurrentLimits.SupplyCurrentLimit = 120_A;
    driveConfig.CurrentLimits.SupplyCurrentLowerLimit = 100_A;
    driveConfig.CurrentLimits.SupplyCurrentLowerTime = 0.5_s;
    driveConfig.CurrentLimits.SupplyCurrentLimitEnable = true;
    driveConfig.CurrentLimits.StatorCurrentLimit = 100_A;
    driveConfig.CurrentLimits.StatorCurrentLimitEnable = true;
    driveConfig.Feedback.SensorToMechanismRatio = DRIVE_GEAR_RATIO;
    driveMotor->GetConfigurator().Apply(driveConfig);
}

void SwerveModule::read() {
    angle = steerPosition->Refresh().GetValue();
    position = drivePosition->Refresh().GetValue();
}

void SwerveModule::write() {
    steerTorqueControl->Position = wantedAngle;
    driveVoltageControl->Velocity = wantedSpeed;
    steerMotor->SetControl(*steerTorqueControl);
    driveMotor->SetControl(*driveVoltageControl);
}
