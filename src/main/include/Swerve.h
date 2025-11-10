#pragma once

#include <frc/geometry/Translation2d.h>
#include <frc/geometry/Rotation2d.h>
#include <frc/geometry/Pose2d.h>
#include <frc/kinematics/SwerveDriveKinematics.h>
#include <frc/estimator/SwerveDrivePoseEstimator.h>
#include <ctre/phoenix6/Pigeon2.hpp>

#include "SwerveModule.h"

class Swerve {
public:
    Swerve();
    frc::Pose2d pose;
private:
    frc::SwerveDriveKinematics<4>* kinematics;
    frc::SwerveDrivePoseEstimator<4>* poseEstimator;
    SwerveModule* fl;
    SwerveModule* fr;
    SwerveModule* bl;
    SwerveModule* br;
};