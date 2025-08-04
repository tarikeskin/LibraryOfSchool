# Kütüphane Yönetim Sistemi Projesi Raporu

## Proje Özeti
Bu proje, C++ programlama dili kullanılarak geliştirilmiş kapsamlı bir kütüphane yönetim sistemidir. Sistem, 5 ana modül üzerine inşa edilmiştir ve çeşitli veri yapıları kullanılarak gerçekleştirilmiştir.

## Kullanılan Veri Yapıları

### 1. Bağlı Liste (BookList)
- Kitap kayıtlarının tutulması
- Kitap ekleme, silme, düzenleme işlemleri
- Kitap arama ve listeleme fonksiyonları

### 2. Yığın (BookStack)
- Ödünç alma işlemlerinin takibi
- LIFO (Last In First Out) prensibiyle çalışma
- Ödünç alınan ve iade edilen kitapların kaydı

### 3. Dairesel Liste (CircularList)
- Raporlama işlemleri
- Ödünç alınan ve iade edilen kitapların raporlanması
- Erişilebilir kitapların listelenmesi

### 4. Kuyruk (BookQueue)
- Kitap talep sistemi
- FIFO (First In First Out) prensibiyle çalışma
- Öncelikli akademik kitap talepleri

### 5. Ağaç (BookTree)
- Filtreleme ve sıralama işlemleri
- Yayın yılı, ödünç süresi gibi kriterlere göre raporlama
- Kategori bazlı filtreleme

### 6. Hash Tablo (BookRecommendationSystem)
- Kitap öneri sistemi
- Kategori bazlı öneriler
- Puan sistemine dayalı öneriler

## Modüller ve İşlevleri

### Modül 1: Temel Kitap İşlemleri
- Kitap ekleme, düzenleme, silme
- Kitap arama ve listeleme
- Hasar notu ekleme ve takibi

### Modül 2: Kullanıcı Koleksiyon Yönetimi
- Koleksiyon oluşturma
- Kitap ekleme/çıkarma
- Okuma durumu takibi

### Modül 3: Talep Sistemi
- Kitap talep etme
- Akademik kitap önceliği
- Talep listesi yönetimi

### Modül 4: Filtreleme ve Raporlama
- Ödünç süresi raporu
- Yayın yılı raporu
- Kombinasyon raporu (1950 öncesi ve 30 gün üzeri ödünç)
- Yayınevi ve dil bazlı filtreleme

### Modül 5: Öneri Sistemi
- Kategori bazlı öneriler
- Puan sistemi
- En yüksek puanlı kitaplar listesi

## Proje Görselleştirmesi

```mermaid
graph TD
    A[Kütüphane Sistemi] --> B[Modül 1: Temel İşlemler]
    A --> C[Modül 2: Koleksiyon]
    A --> D[Modül 3: Talepler]
    A --> E[Modül 4: Raporlama]
    A --> F[Modül 5: Öneriler]
    
    B --> B1[BookList]
    C --> C1[CircularList]
    D --> D1[BookQueue]
    E --> E1[BookTree]
    F --> F1[BookRecommendationSystem]
```

## Önemli Fonksiyonlar ve Açıklamaları

### LibrarySystem Sınıfı
- `initializeDefaultBooks()`: Varsayılan kitapların sisteme yüklenmesi
- `run()`: Ana sistem döngüsü
- `staffMenu()` ve `userMenu()`: Kullanıcı arayüzleri

### BookRecommendationSystem Sınıfı
- `addBook()`: Kitap ekleme ve kategori eşleştirme
- `getRecommendations()`: Kategori bazlı öneri listesi oluşturma
- `updateCategoryRatings()`: Kategori puanlarını güncelleme

### BookTree Sınıfı
- `reportCombined()`: 1950 öncesi ve 30 gün üzeri ödünç kitapları listeleme
- `filterAndListByCategory()`: Kategori bazlı filtreleme
- `reportByBorrowDuration()`: Ödünç süresi raporu

## Sonuç
Proje, modern bir kütüphane sisteminin ihtiyaç duyduğu tüm temel özellikleri karşılamaktadır. Kullanılan veri yapıları, işlemlerin verimli bir şekilde gerçekleştirilmesini sağlamaktadır. Özellikle 5. modülde eklenen öneri sistemi, kullanıcı deneyimini iyileştirmekte ve kütüphane kaynaklarının daha etkin kullanımını desteklemektedir. 