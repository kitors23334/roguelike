#include "OneHitBreakCommand.h"

void OneHitBreakCommand::execute(BlockHitReceiver& receiver) const {
    receiver.commandHitCount() = receiver.commandHitPoints();
}
