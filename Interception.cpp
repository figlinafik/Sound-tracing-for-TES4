#include "obse_common/SafeWrite.h"

// Упрощенная структура OSound в памяти Oblivion 1.2.0416
struct OblivionSound {
    void* vtbl;                      // +0x00
    UInt32 unk04[3];                 // +0x04
    IDirectSoundBuffer8* dsBuffer;   // +0x10 (Вторичный буфер DirectSound)
    IDirectSound3DBuffer8* ds3DBuf;  // +0x14 (3D интерфейс буфера)
    // ... остальные поля
};

typedef void (__thiscall* _OSound_SetPosition)(OblivionSound* _this, float x, float y, float z);
_OSound_SetPosition Original_SetPosition = (_OSound_SetPosition)0x006AE2C0;

void __fastcall Hook_OSound_SetPosition(OblivionSound* _this, void* edx, float x, float y, float z) {
    // 1. Вызываем оригинальную функцию игры (она обновит позицию в IDirectSound3DBuffer8)
    Original_SetPosition(_this, x, y, z);

    if (!_this || !_this->dsBuffer) {
        return;
    }

    // 2. Запрашиваем интерфейс IKsPropertySet у вторичного буфера DirectSound
    IKsPropertySet* pPropSet = nullptr;
    HRESULT hr = _this->dsBuffer->QueryInterface(IID_IKsPropertySet, (void**)&pPropSet);
    
    // Если DSOAL активен (или стоит аппаратная карта Creative), QueryInterface вернет S_OK
    if (SUCCEEDED(hr) && pPropSet) {
        NiPoint3 soundPos = { x, y, z };
        bool occluded = IsSoundOccluded_Oblivion(soundPos);

        // Значение в миллибелах (mB): 0 = нет преграды, -10000 = полная тишина.
        // -2500 mB дает реалистичный эффект глухого звука за каменной стеной.
        LONG occlusionValue = occluded ? -2500 : 0;
        
        // Соотношение среза низких частот (0.0f - срезать всё, 1.0f - не трогать НЧ, глушить только ВЧ)
        FLOAT lfRatio = occluded ? 0.25f : 1.0f;

        pPropSet->Set(
            DSPROPSETID_EAX30_BufferProperties,
            DSPROPERTY_EAXBUFFER_OCCLUSION,
            nullptr, 0,
            &occlusionValue, sizeof(LONG)
        );

        pPropSet->Set(
            DSPROPSETID_EAX30_BufferProperties,
            DSPROPERTY_EAXBUFFER_OCCLUSIONLFRATIO,
            nullptr, 0,
            &lfRatio, sizeof(FLOAT)
        );

        // Обязательно освобождаем COM-указатель
        pPropSet->Release();
    }
}

// Установка хука при загрузке плагина xOBSE
void InstallAudioHook() {
    // Перезаписываем вызов или VTable метода SetPosition
    WriteRelJump(0x006AE2C0, (UInt32)&Hook_OSound_SetPosition);
}
