#include "obse/GameObjects.h"
#include "obse/NiNodes.h"
#include "obse/HavokCollision.h" // Заголовки Havok из xOBSE

constexpr float HAVOK_SCALE = 0.0142875f;

bool IsSoundOccluded_Oblivion(const NiPoint3& soundPos) {
    PlayerCharacter* player = *g_thePlayer;
    if (!player || !player->parentCell) {
        return false;
    }

    // Получаем физический мир ячейки (в xOBSE обернут в bhkWorld)
    bhkWorld* world = player->parentCell->GetbhkWorld();
    if (!world || !world->world) {
        return false;
    }

    // Координаты камеры игрока (в Oblivion в режиме от 1-го лица удобно брать player->firstPersonNiNode или camera)
    NiNode* cameraNode = player->GetNiNode();
    if (!cameraNode) return false;

    NiPoint3 startPos = cameraNode->m_worldTransform.pos;
    startPos.z += 120.0f; // Поправка на уровень глаз (~120 игровых единиц), если берем корень актера

    // Структура рейкаста Havok 3.x (используется в Oblivion)
    bhkWorld::PickData pickData{};
    pickData.from.x = startPos.x * HAVOK_SCALE;
    pickData.from.y = startPos.y * HAVOK_SCALE;
    pickData.from.z = startPos.z * HAVOK_SCALE;

    pickData.to.x = soundPos.x * HAVOK_SCALE;
    pickData.to.y = soundPos.y * HAVOK_SCALE;
    pickData.to.z = soundPos.z * HAVOK_SCALE;

    // Фильтр коллизий: проверяем только статическую геометрию (стены, ландшафт)
    // В Oblivion слой Static = 1
    pickData.filterInfo = (1 << 0); 

    // В Oblivion 1.2.0416 физика работает в основном потоке или синхронизирована с кадром,
    // но при вызове из звукового потока лучше использовать критическую секцию (world->Lock())
    world->PickObject(&pickData);

    // Если луч во что-то уперся до достижения 98% пути к источнику звука
    if (pickData.hitFraction < 0.98f && pickData.collidable != nullptr) {
        return true;
    }

    return false;
}
