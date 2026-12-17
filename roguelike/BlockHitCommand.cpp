#include "BlockHitCommand.h"

void RegisterBlockHitCommand::execute(BlockHitReceiver& receiver) const {
    ++receiver.commandHitCount();
}
