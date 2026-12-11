#include "ControlCommands.h"

ControlCommands::ControlCommands() {
    startRequested = false;
    stopRequested = false;
    resetRequested = false;
}

void ControlCommands::requestStart() {
    startRequested = true;
}

void ControlCommands::requestStop() {
    stopRequested = true;
}

void ControlCommands::requestReset() {
    resetRequested = true;
}

bool ControlCommands::consumeStart() {
    if (startRequested) {
        startRequested = false;
        return true;
    }
    return false;
}

bool ControlCommands::consumeStop() {
    if (stopRequested) {
        stopRequested = false;
        return true;
    }
    return false;
}

bool ControlCommands::consumeReset() {
    if (resetRequested) {
        resetRequested = false;
        return true;
    }
    return false;
}

void ControlCommands::clear() {
    startRequested = false;
    stopRequested = false;
    resetRequested = false;
}