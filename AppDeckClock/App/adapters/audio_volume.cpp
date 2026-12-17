#include "audio_volume.h"

#include <algorithm>
#include <qt_windows.h>
#include <objbase.h>
#include <endpointvolume.h>
#include <mmdeviceapi.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

namespace {
// Looked up every time: the default device changes when headphones are plugged.
ComPtr<IAudioEndpointVolume> audio_volume_endpoint()
{
    ComPtr<IMMDeviceEnumerator> enumerator;
    ComPtr<IMMDevice> device;
    ComPtr<IAudioEndpointVolume> volume;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&enumerator))))
        return volume;
    if (FAILED(enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device)))
        return volume;
    device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                     reinterpret_cast<void **>(volume.GetAddressOf()));
    return volume;
}
}

bool audio_volume_read(int &level, bool &muted)
{
    const auto volume = audio_volume_endpoint();
    float scalar = 0.0f;
    BOOL mute = FALSE;
    if (!volume || FAILED(volume->GetMasterVolumeLevelScalar(&scalar)) || FAILED(volume->GetMute(&mute)))
        return false;
    level = int(scalar * 100.0f + 0.5f);
    muted = mute != FALSE;
    return true;
}

bool audio_volume_write(int level)
{
    const auto volume = audio_volume_endpoint();
    if (!volume)
        return false;
    level = std::clamp(level, 0, 100);
    if (level > 0)
        volume->SetMute(FALSE, nullptr);
    return SUCCEEDED(volume->SetMasterVolumeLevelScalar(level / 100.0f, nullptr));
}
