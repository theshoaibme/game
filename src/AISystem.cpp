#include "../include/AISystem.h"
#include <cmath>

void AISystem::update(float dt, ECSCoordinator& ecs, const std::vector<Entity>& entities, Entity targetEntity) {
    if (!ecs.hasComponent<TransformComponent>(targetEntity)) return;
    auto& targetTrans = ecs.getComponent<TransformComponent>(targetEntity);

    for (Entity entity : entities) {
        if (!ecs.hasComponent<AIComponent>(entity) || !ecs.hasComponent<TransformComponent>(entity)) continue;
        
        auto& ai = ecs.getComponent<AIComponent>(entity);
        auto& trans = ecs.getComponent<TransformComponent>(entity);
        
        float diffX = targetTrans.position.x - trans.position.x;
        float distance = std::abs(diffX);
        
        // Update Direction to face target
        if (ecs.hasComponent<DirectionComponent>(entity)) {
            auto& dir = ecs.getComponent<DirectionComponent>(entity);
            dir.direction = (diffX > 0) ? Direction::Right : Direction::Left;
        }

        switch (ai.state) {
            case AIState::Idle:
                if (distance < ai.detectionRange) {
                    ai.state = AIState::Chase;
                }
                break;
                
            case AIState::Chase:
                if (distance <= ai.attackRange) {
                    ai.state = AIState::Attack;
                    ai.stateTimer = 0.5f; 
                } else {
                    float moveDir = (diffX > 0) ? 1.0f : -1.0f;
                    trans.position.x += moveDir * 5.0f * dt; 

                    // Auto-Jump Logic: jump if player is above or just randomly to close distance
                    if (ecs.hasComponent<VelocityComponent>(entity)) {
                        auto& vel = ecs.getComponent<VelocityComponent>(entity);
                        if (vel.isGrounded && (rand() % 100 < 1)) { // 1% chance per frame to jump
                            vel.velocity.y = 10.0f;
                            vel.isGrounded = false;
                        }
                    }
                }
                break;
                
            case AIState::Attack:
                if (ecs.hasComponent<CombatComponent>(entity)) {
                    auto& combat = ecs.getComponent<CombatComponent>(entity);
                    if (!combat.isAttacking) {
                        combat.isAttacking = true;
                        combat.attackTimer = combat.attackDuration;

                        // Deal damage to Hero
                        if (distance <= ai.attackRange + 1.0f && ecs.hasComponent<HealthComponent>(targetEntity)) {
                            auto& health = ecs.getComponent<HealthComponent>(targetEntity);
                            health.currentHealth -= 10.0f;
                            if (health.currentHealth <= 0) {
                                health.currentHealth = 0;
                                health.isAlive = false;
                            }
                        }
                    }
                }
                ai.stateTimer -= dt;
                if (ai.stateTimer <= 0) {
                    ai.state = AIState::Cooldown;
                    ai.stateTimer = 1.2f; 
                }
                break;
                
            case AIState::Cooldown:
                ai.stateTimer -= dt;
                if (ai.stateTimer <= 0) {
                    ai.state = AIState::Chase;
                }
                break;
        }

        // Apply kick texture if attacking (Simple state-to-texture mapping)
        if (ecs.hasComponent<SpriteComponent>(entity)) {
            auto& sprite = ecs.getComponent<SpriteComponent>(entity);
            if (ai.state == AIState::Attack) {
                // Determine which frame to show based on attackTimer
                if (ecs.hasComponent<CombatComponent>(entity)) {
                    auto& combat = ecs.getComponent<CombatComponent>(entity);
                    int frame = 5 - (int)(combat.attackTimer / (combat.attackDuration / 5.0f));
                    if (frame < 1) frame = 1;
                    if (frame > 5) frame = 5;
                    
                    // Use "enemy_kick_" for anything with AIComponent for now
                    sprite.textureName = "enemy_kick_" + std::to_string(frame);
                }
            }
        }
    }
}
