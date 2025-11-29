# 🚀 Algorithm Visualizer

Bu proje, Veri Yapıları ve Algoritmalar (Data Structures) dersinde öğrenilen yapıların çalışma mantığını görselleştirmek için geliştirilmiş, etkileşimli bir eğitim aracıdır.

**C++**, **SFML** (Grafik Motoru) ve **ImGui** (Arayüz) kullanılarak geliştirilmiştir.

## 🎥 Özellikler
* **Linked List (Bağlı Liste):** Sona ekleme, aradan silme ve görsel pointer takibi (Ok çizimi).
* **Stack (Yığın):** LIFO (Last-In-First-Out) mantığıyla çalışan dikey görselleştirme.
* **Queue (Kuyruk):** FIFO (First-In-First-Out) mantığıyla çalışan yatay görselleştirme.
* **Dinamik Görsellik:** Eleman eklendiğinde/silindiğinde otomatik hizalama (Auto-Reorganize).
* **Polimorfizm:** OOP mimarisi sayesinde tek pencerede modlar arası geçiş.

## 🛠️ Kullanılan Teknolojiler
* C++17 / C++20 standardı
* [SFML 3.0](https://www.sfml-dev.org/) - Grafik ve Pencere Yönetimi
* [Dear ImGui](https://github.com/ocornut/imgui) - Kullanıcı Arayüzü (GUI)
* [vcpkg](https://github.com/microsoft/vcpkg) - Paket Yöneticisi

## ⚙️ Kurulum ve Çalıştırma

Bu projeyi kendi bilgisayarınızda çalıştırmak için:

1.  Repoyu klonlayın:
    ```bash
    git clone [https://github.com/KULLANICI_ADIN/Algorithm-Visualizer.git](https://github.com/yigitatacankoy/Algorithm-Visualizer.git)
    ```
2.  Visual Studio 2022 (veya üzeri) ile açın.
3.  `vcpkg` entegrasyonunun yapılı olduğundan emin olun. Gerekli kütüphaneler:
    ```bash
    vcpkg install sfml imgui-sfml
    ```
4.  Projeyi **x64** modunda derleyip çalıştırın.

---