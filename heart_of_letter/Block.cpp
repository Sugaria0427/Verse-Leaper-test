#include "Block.h"

Block::Block(GameObject::Tag _tag, Animation* _animation, Box* _Box)
    : GameObject(_tag, _animation, _Box) {
    initCollisionBox();
}

Block::Block(const Block& block)
    : GameObject(block) {
    initCollisionBox();
}

void Block::update(int delta) {
    if (isExist_) {
        updatePosition();
        this->animation->updateIdxFrame(delta);
        // Åö×²ÏäÒÆ¶¯
        this->collisionBox->setBox(this->getBoxX(), this->getBoxY(), this->getBoxWidth(), this->getBoxHeight());
    }
    else {
    }
}

void Block::initCollisionBox()
{
    // ´´½¨Åö×²Ïä
    collisionBox = CollisionManager::instance()->creatCollisionBox(this, box->getX(), box->getY(), box->getWidth(), box->getHeight());
    this->collisionBox->setLayerSrc(CollisionBox::Layer::Block);
    this->collisionBox->setLayerDst(CollisionBox::Layer::Player);
    this->setExist(true);
    collisionBox->setOnCollide(
        [this](CollisionBox* boxDst) {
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
				player->setWillTeleport(true);
				MapManager::instance()->setCurrentMap(MapManager::Map::Map02);
				player->setBoxX(0);
				player->setBoxY(0);
				break;
			case GameObject::Tag::Block_Teleport2:
                player->setJumpSpeed(-25);
                player->setWillTeleport(true);
                MapManager::instance()->setCurrentMap(MapManager::Map::Map01);
				break;
			default:
				break;
            };
        }
    );
}
