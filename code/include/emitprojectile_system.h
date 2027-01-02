#pragma once

#include "flecs.h"

#include "event_bus.h"


void emitprojectile_system_update(ecs_iter_t *it);
void emitprojectile_sys_subscribe(EventBus_t *event_bus);
