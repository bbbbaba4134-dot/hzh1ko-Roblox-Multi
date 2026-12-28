# ROBLOX MULTI

Roblox'un tek hesap sinirlamasini kaldirarak ayni bilgisayarda birden fazla Roblox hesabiyla ayni anda oynama imkani saglayan acik kaynak kodlu bir aractir.

![Windows](https://img.shields.io/badge/Platform-Windows%2010%2F11-blue)
![C++20](https://img.shields.io/badge/Language-C%2B%2B20-orange)
![License](https://img.shields.io/badge/License-MIT-green)
![Architecture](https://img.shields.io/badge/Arch-x64-lightgrey)

---

## Nasil Calisir?

Roblox, ayni anda yalnizca bir oyun penceresi acilmasina izin verir. Bunu Windows isletim sisteminde **singleton event** adinda bir kilit mekanizmasiyla saglar. Bu kilit sayesinde ikinci bir Roblox penceresi acilmak istendiginde sistem bunu engeller.

**ROBLOX MULTI** bu kilidi kaldirarak birden fazla Roblox penceresi acmanizi saglar. Teknik olarak su adimlari uygular:

1. **Process Tarama** -- `CreateToolhelp32Snapshot` API'si ile calisan tum islemleri tarar ve `RobloxPlayerBeta.exe` islemlerini bulur.
2. **Handle Listeleme** -- `NtQuerySystemInformation(SystemHandleInformation)` ile sistemdeki tum acik handle'lari listeler.
3. **Handle Tanimlama** -- Her bir handle icin `NtQueryObject(ObjectNameInformation)` ile ismini sorgular.
4. **Singleton Kilidi Kaldirma** -- Ismi `roblox_singletonevent` olan handle'lari `DuplicateHandle` fonksiyonunu `DUPLICATE_CLOSE_SOURCE` bayragi ile cagirarak uzaktan kapatir.
5. **Yeni Pencere** -- Kilit kaldirildiktan sonra yeni bir Roblox penceresi acilabilir hale gelir.

> **Not:** Hicbir oyun dosyasi degistirilmez, hicbir kod enjekte edilmez. Yalnizca isletim sistemi seviyesinde bir kilit handle'i kapatilir.

---

## Ozellikler

- **Coklu Hesap Destegi** -- Ayni anda farkli Roblox hesaplariyla oynama
- **7 Dil Destegi** -- Turkce, Ingilizce, Ispanyolca, Almanca, Fransizca, Portekizce, Italyanca
- **Ozel Arayuz** -- GDI tabanli, koyu temali, gradient arka planli modern gorunum
- **Aktif Oyun Sayaci** -- Calisan Roblox pencere sayisini canli gosterir
- **Yonetici Yetkisi** -- Handle islemleri icin otomatik UAC yukseltme
- **Hafif** -- Harici kutuphane bagimliligi yok, saf Win32 API

---

## Kullanim

1. **ROBLOX MULTI**'yi yonetici olarak calistirin
2. Roblox'u acin ve bir oyuna girin
3. **"Yeni Oyun Ac"** butonuna basin
4. Yeni acilan Roblox penceresinde farkli bir hesaba gecis yapin
5. Ikinci hesapla istediginiz sunucuya girin
6. Islem tekrarlanabilir -- her basilista yeni bir pencere acilir

---

## Derleme (Build)

### Gereksinimler

| Gereksinim | Surum |
|---|---|
| Windows | 10 / 11 x64 |
| Visual Studio | 2022 (C++ Desktop workload) |
| CMake | 3.20+ |

### CMake ile Derleme

```bash
git clone https://github.com/KULLANICI_ADINIZ/RobloxMulti.git
cd RobloxMulti
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

Cikan dosya: `build/Release/RobloxMulti.exe`

### Dogrudan MSVC ile Derleme

Visual Studio Developer Command Prompt'ta:

```bash
cl /std:c++20 /O2 /W4 /utf-8 /DUNICODE /D_UNICODE /DWIN32_LEAN_AND_MEAN /DNOMINMAX ^
   /Fe:RobloxMulti.exe ^
   src\main.cpp src\singleton_closer.cpp src\process.cpp ^
   /link /SUBSYSTEM:WINDOWS /MANIFEST:EMBED /MANIFESTINPUT:app.manifest ^
   ntdll.lib comctl32.lib msimg32.lib shell32.lib gdi32.lib user32.lib kernel32.lib
```

---

## Proje Yapisi

```
RobloxMulti-Source/
├── CMakeLists.txt              # CMake build dosyasi
├── app.manifest                # UAC admin yetkisi + Windows uyumluluk
├── BUILD.md                    # Kisa derleme talimati
├── README.md                   # Bu dosya
└── src/
    ├── main.cpp                # Win32 GUI - pencere, cizim, olay yonetimi
    ├── singleton_closer.h      # Handle kapatma - header
    ├── singleton_closer.cpp    # NtQuerySystemInformation ile handle bulma ve kapatma
    ├── process.h               # Process tarama - header
    ├── process.cpp             # CreateToolhelp32Snapshot ile Roblox process bulma
    └── lang.h                  # 7 dil icin tum arayuz metinleri
```

---

## Teknik Detaylar

### Kullanilan Windows API'leri

| API | Amac |
|---|---|
| `NtQuerySystemInformation` | Sistem genelinde tum handle'lari listeleme |
| `NtQueryObject` | Handle isimlerini sorgulama |
| `DuplicateHandle` | Uzak islemdeki handle'i kapatma (DUPLICATE_CLOSE_SOURCE) |
| `CreateToolhelp32Snapshot` | Calisan islemleri listeleme |
| `Process32First/Next` | Islem listesinde gezinme |
| `CreateWindowExW` | Ana pencere olusturma |
| `GradientFill` | Gradient arka plan cizimi |
| `CreateRoundRectRgn` | Yuvarlak koseli buton ve paneller |

### Hedef Handle

```
\BaseNamedObjects\roblox_singletonevent
```

Bu, Roblox'un tek ornek calismasini saglayan Windows Event nesnesidir. Kapatildiginda yeni bir Roblox ornegi baslatilabilir.

---

## Onemli Notlar

- **Yonetici yetkisi gereklidir** -- Handle islemleri icin `SeDebugPrivilege` ayricaligi gerekir
- **Oyun dosyalari degistirilmez** -- Hicbir dosya yamalanmaz veya degistirilmez
- **Kod enjeksiyonu yoktur** -- Roblox islemine kod enjekte edilmez
- **Antivirüs uyarisi** -- Handle manipulasyonu yapan programlar bazi antiviruslerde false positive tetikleyebilir. Kaynak kodu aciktir, kendiniz derleyebilirsiniz.

---

## Lisans

Bu proje MIT Lisansi altinda yayinlanmistir. Detaylar icin [LICENSE](LICENSE) dosyasina bakin.

---

## Iletisim

Discord: **hzh1ko**

---

> **Bu arac ucretsizdir. Asla para odemeyin. / This tool is free. Never pay for this.**
