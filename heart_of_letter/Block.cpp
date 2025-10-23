#include "Block.h"
#include "Player.h"

Block::Block(GameObject::Tag _tag, Animation* _animation, Box* _Box)
    : GameObject(_tag, _animation, _Box) {
    initCollisionBox();
}

Block::Block(const Block& block)
    : GameObject(block) {
    initCollisionBox();
}

Block::~Block()
{
    switch (this->getTag()) {
    case Tag::Block_Mist01:
        this->initCollisionBox();
        break;
    case Tag::Block_Mist02:
        this->initCollisionBox();
        break;
    default:
        break;
    }
}

GameObject* Block::clone() {
    Block* block = nullptr;
    switch (this->getTag()) {
    case Tag::Block_Mist01:
        this->initCollisionBox();
        return this;
        break;
    case Tag::Block_Mist02:
        this->initCollisionBox();
        return this;
        break;
    case Tag::Block_Cloud:
        block = new Block(*this);
        block->setExist(false);
        return block;
        break;
    default:
        return new Block(*this);
        break;
    }
}

void Block::beDeleted() {
    switch (this->getTag()) {
    case Tag::Block_Mist01:
        return;
        break;
    case Tag::Block_Mist02:
        return;
        break;
    default:
        delete this;
        break;
    }
}

void Block::update(int delta) {
    if (isExist_) {
        updatePosition();
        this->animation->updateIdxFrame(delta);
        // 碰撞箱移动
        this->collisionBox->setBox(this->getBoxX(), this->getBoxY(), this->getBoxWidth(), this->getBoxHeight());
    }
    else {
    }
}

void Block::initCollisionBox()
{
    // 创建碰撞箱
    collisionBox = CollisionManager::instance()->creatCollisionBox(this, box->getX(), box->getY(), box->getWidth(), box->getHeight());
    this->collisionBox->setLayerSrc(CollisionBox::Layer::Block);
    this->collisionBox->setLayerDst(CollisionBox::Layer::Player);
    collisionBox->setOnCollide(
        [this](CollisionBox* boxDst) {
            sound_jump = sound_jump_normal;
			Player* player = dynamic_cast<Player*>(boxDst->getOwner());
			Vector2 position = Vector2(0, 0);
            switch (this->getTag()) {
            case GameObject::Tag::Block_Grass:
				boxDst->getOwner()->setJumpSpeed(-25);
                sound_run = sound_run_grass;
                break;
            case GameObject::Tag::Block_Ice:
				boxDst->getOwner()->setJumpSpeed(-25);
                sound_run = sound_run_ice;
                break;
            case GameObject::Tag::Block_Cloud:
				boxDst->getOwner()->setJumpSpeed(-25);
                sound_run = sound_run_ice;
                break;
            case GameObject::Tag::Block_JumpPad:
				sound_jump = sound_jumpPad;
                boxDst->getOwner()->setJumpSpeed(-40);
				break;
            case GameObject::Tag::Block_SavePoint:
                boxDst->getOwner()->setJumpSpeed(-25);
                position = Vector2(this->getBoxX(), this->getBoxY() - boxDst->getOwner()->getBoxHeight());
                boxDst->getOwner()->setLastSavePointPosition(position);
				boxDst->getOwner()->setLastSavePointMap(MapManager::instance()->getCurrentMap());
                break;
			case GameObject::Tag::Block_Teleport:
				player->setJumpSpeed(-25);
                // 告诉GameScene玩家要传送了
				player->setWillTeleport(true);
				MapManager::instance()->setCurrentMap("initialMap");
				player->setBoxX(0);
				player->setBoxY(0);
				break;
			case GameObject::Tag::Block_Teleport2:
                player->setJumpSpeed(-25);
                player->setWillTeleport(true);
                MapManager::instance()->setCurrentMap("iceMap");
				break;
			default:
				break;
            };
        }
    );
    if (!this->isExist()) collisionBox->setCollidable(false);
    else collisionBox->setCollidable(true);
}
