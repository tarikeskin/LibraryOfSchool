//TARIK EMRE KESKİN
//OKUL NUMARASI: B241200371

#include "LibrarySystem.h"
#include <iostream>
#include <ctime>
#include <locale>

std::string getCurrentDate() {
    time_t now = time(0);
    tm ltm;
    localtime_s(&ltm, &now);
    return std::to_string(1900 + ltm.tm_year) + "-" +
        std::to_string(1 + ltm.tm_mon) + "-" +
        std::to_string(ltm.tm_mday);
}

LibrarySystem::LibrarySystem() {
    initializeDefaultBooks();
}

void LibrarySystem::initializeDefaultBooks() {
    Book* book1 = bookList.addBook(1, "Çalıkuşu", "Reşat Nuri Güntekin", 541, 1922, Language::Turkish, PublisherType::Domestic, "İnkılap", Category::Literature);
    Book* book2 = bookList.addBook(2, "Mai ve Siyah", "Halit Ziya Uşaklıgil", 400, 1897, Language::Turkish, PublisherType::Domestic, "Can", Category::Literature);
    Book* book3 = bookList.addBook(3, "Yaban", "Yakup Kadri Karaosmanoğlu", 215, 1932, Language::Turkish, PublisherType::Domestic, "İletişim", Category::Literature);
    Book* book4 = bookList.addBook(4, "Sinekli Bakkal", "Halide Edip Adıvar", 425, 1936, Language::Turkish, PublisherType::Domestic, "Can", Category::Literature);

    Book* book5 = bookList.addBook(5, "İnce Memed", "Yaşar Kemal", 450, 1955, Language::Turkish, PublisherType::Domestic, "Yapı Kredi", Category::Fiction);
    Book* book6 = bookList.addBook(6, "Tutunamayanlar", "Oğuz Atay", 724, 1972, Language::Turkish, PublisherType::Domestic, "İletişim", Category::Fiction);
    Book* book7 = bookList.addBook(7, "Kara Kitap", "Orhan Pamuk", 436, 1990, Language::Turkish, PublisherType::Domestic, "Yapı Kredi", Category::Fiction);
    Book* book8 = bookList.addBook(8, "Tehlikeli Oyunlar", "Oğuz Atay", 480, 1973, Language::Turkish, PublisherType::Domestic, "İletişim", Category::Fiction);

    Book* book9 = bookList.addBook(9, "Pride and Prejudice", "Jane Austen", 432, 1813, Language::English, PublisherType::Foreign, "Penguin Classics", Category::Literature);
    Book* book10 = bookList.addBook(10, "1984", "George Orwell", 328, 1949, Language::English, PublisherType::Foreign, "Secker and Warburg", Category::Fiction);
    Book* book11 = bookList.addBook(11, "To Kill a Mockingbird", "Harper Lee", 281, 1960, Language::English, PublisherType::Foreign, "Grand Central", Category::Fiction);
    Book* book12 = bookList.addBook(12, "The Great Gatsby", "F. Scott Fitzgerald", 180, 1925, Language::English, PublisherType::Foreign, "Scribner", Category::Literature);

    Book* book13 = bookList.addBook(13, "The Alchemist", "Paulo Coelho", 197, 1988, Language::English, PublisherType::Foreign, "HarperOne", Category::Fiction);
    Book* book14 = bookList.addBook(14, "Norwegian Wood", "Haruki Murakami", 296, 1987, Language::English, PublisherType::Foreign, "Vintage", Category::Fiction);
    Book* book15 = bookList.addBook(15, "The Kite Runner", "Khaled Hosseini", 371, 2003, Language::English, PublisherType::Foreign, "Riverhead", Category::Fiction);
    Book* book16 = bookList.addBook(16, "The Road", "Cormac McCarthy", 287, 2006, Language::English, PublisherType::Foreign, "Vintage", Category::Fiction);

    Book* book17 = bookList.addBook(17, "Kozmos", "Carl Sagan", 396, 1980, Language::Turkish, PublisherType::Foreign, "Altın Kitaplar", Category::Science);
    Book* book18 = bookList.addBook(18, "Var mısın?", "Doğan Cüceloğlu", 330, 2021, Language::Turkish, PublisherType::Domestic, "Kronik", Category::Philosophy);
    Book* book19 = bookList.addBook(19, "A Brief History of Time", "Stephen Hawking", 256, 1988, Language::English, PublisherType::Foreign, "Bantam", Category::Science);
    Book* book20 = bookList.addBook(20, "Sapiens", "Yuval Noah Harari", 512, 2011, Language::English, PublisherType::Foreign, "Harper", Category::History);

    Book* book21 = bookList.addBook(21, "The Stand", "Stephen King", 1152, 1978, Language::English, PublisherType::Foreign, "Doubleday", Category::Fiction);
    Book* book22 = bookList.addBook(22, "Atlas Shrugged", "Ayn Rand", 1168, 1957, Language::English, PublisherType::Foreign, "Random House", Category::Philosophy);
    Book* book23 = bookList.addBook(23, "Infinite Jest", "David Foster Wallace", 1079, 1996, Language::English, PublisherType::Foreign, "Little, Brown", Category::Fiction);
    Book* book24 = bookList.addBook(24, "The Lord of the Rings", "J.R.R. Tolkien", 1178, 1954, Language::English, PublisherType::Foreign, "Allen & Unwin", Category::Fiction);
    Book* book25 = bookList.addBook(25, "War and Peace", "Leo Tolstoy", 1225, 1869, Language::English, PublisherType::Foreign, "The Russian Messenger", Category::Literature);

    Book* books[] = { book1, book2, book3, book4, book5, book6, book7, book8, book9, book10,
                     book11, book12, book13, book14, book15, book16, book17, book18, book19, book20,
                     book21, book22, book23, book24, book25 };

    for (Book* book : books) {
        if (book) {
            bookTree.insert(book, getCurrentDate());
            recommendationSystem.addBook(book);
        }
    }
}

void LibrarySystem::run() {
    while (true) {
        int choice = showMainMenu();
        switch (choice) {
        case 1:
            staffMenu();
            break;
        case 2:
            userMenu();
            break;
        case 3:
            std::cout << "Goodbye!\n";
            return;
        default:
            std::cout << "Invalid choice!\n";
        }
    }
}

int LibrarySystem::showMainMenu() {
    std::cout << "\n+----------------------------------------+\n";
    std::cout << "| Ana Menu                                |\n";
    std::cout << "+----------------------------------------+\n";
    std::cout << "| 1. Personel Girisi                     |\n";
    std::cout << "| 2. Kullanici Girisi                    |\n";
    std::cout << "| 3. Cikis                               |\n";
    std::cout << "+----------------------------------------+\n";

    int choice;
    std::cout << "Seciminiz: ";
    std::cin >> choice;
    std::cin.ignore();
    return choice;
}

void LibrarySystem::staffMenu() {
    while (true) {
        std::cout << "\n+----------------------------------------+\n";
        std::cout << "| Personel Girisi                         |\n";
        std::cout << "+----------------------------------------+\n";
        std::cout << "| MODUL 1:                               |\n";
        std::cout << "| 1. Kitap Ekle                          |\n";
        std::cout << "| 2. Kitap Duzenle                       |\n";
        std::cout << "| 3. Kitap Sil                           |\n";
        std::cout << "| 4. Kitaplari Listele                   |\n";
        std::cout << "| 5. Kitap Ara                           |\n";
        std::cout << "| 6. Sayfa Sayisina Gore Sirala         |\n";
        std::cout << "| 7. En Eski 5 Kitabi Listele           |\n";
        std::cout << "| 8. Hasar Notu Ekle                    |\n";
        std::cout << "| 9. Hasarli Kitaplari Listele          |\n";
        std::cout << "| 10. Toplam Kitap Sayisini Getir       |\n";
        std::cout << "| MODUL 2:                               |\n";
        std::cout << "| 11. Odunc Alinan Kitap Raporu         |\n";
        std::cout << "| 12. Iade Edilen Kitap Raporu          |\n";
        std::cout << "| 13. Erisilebilir Kitaplari Listele    |\n";
        std::cout << "| MODUL 3:                               |\n";
        std::cout << "| 14. Talep Islemleri                    |\n";
        std::cout << "| MODUL 4:                               |\n";
        std::cout << "| 15. Odunc Suresi Raporu               |\n";
        std::cout << "| 16. Yayin Yili Raporu                 |\n";
        std::cout << "| 17. Kombinasyon Raporu                |\n";
        std::cout << "| 18. Yayinevi Turune Gore Listele      |\n";
        std::cout << "| 19. Dile Gore Listele                 |\n";
        std::cout << "| 20. Sayfa Sayisina Gore Listele       |\n";
        std::cout << "| MODUL 5:                               |\n";
        std::cout << "| 21. Kategori Bazli Onerileri Listele  |\n";
        std::cout << "| 22. En Yuksek Puanli Kitaplari Goster |\n";
        std::cout << "| 23. Kategori Ortalama Puanlarini Goster|\n";
        std::cout << "| 24. Cikis                             |\n";
        std::cout << "+----------------------------------------+\n";

        int choice;
        std::cout << "Seciminiz: ";
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 14) {
            staffQueueMenu();
        }
        else if (choice == 24) {
            return;
        }
        else if (choice >= 15 && choice <= 20) {
            switch (choice) {
            case 15:
                bookTree.reportByBorrowDuration();
                break;
            case 16:
                bookTree.reportByPublicationYear();
                break;
            case 17:
                bookTree.reportCombined();
                break;
            case 18:
                bookTree.filterAndListByPublisher();
                break;
            case 19:
                bookTree.filterAndListByLanguage();
                break;
            case 20:
                bookTree.filterAndListByPageCount();
                break;
            }
        }
        else if (choice >= 21 && choice <= 23) {
            switch (choice) {
            case 21: {
                std::cout << "\nKategori seciniz:\n";
                std::cout << "1. Fiction\n2. NonFiction\n3. Science\n";
                std::cout << "4. History\n5. Philosophy\n6. Literature\n7. Academic\n";
                int catChoice;
                std::cin >> catChoice;
                Category cat;
                switch (catChoice) {
                case 1: cat = Category::Fiction; break;
                case 2: cat = Category::NonFiction; break;
                case 3: cat = Category::Science; break;
                case 4: cat = Category::History; break;
                case 5: cat = Category::Philosophy; break;
                case 6: cat = Category::Literature; break;
                case 7: cat = Category::Academic; break;
                default: cat = Category::Fiction;
                }
                auto recommendations = recommendationSystem.getRecommendations(cat);
                std::cout << "\nSeçilen kategorideki en yüksek puanlı kitaplar:\n";
                for (const auto& book : recommendations) {
                    std::cout << "Kitap: " << book->getTitle()
                        << ", Yazar: " << book->getAuthor()
                        << ", Ortalama Puan: " << book->getAverageRating() << "\n";
                }
                break;
            }
            case 22: {
                auto topRated = recommendationSystem.getTopRatedBooks();
                std::cout << "\nEn yüksek puanlı kitaplar:\n";
                for (const auto& book : topRated) {
                    std::cout << "Kitap: " << book->getTitle()
                        << ", Yazar: " << book->getAuthor()
                        << ", Ortalama Puan: " << book->getAverageRating() << "\n";
                }
                break;
            }
            case 23: {
                std::cout << "\nKategori bazında ortalama puanlar:\n";
                for (int i = 0; i < 7; i++) {
                    Category cat = static_cast<Category>(i);
                    float avgRating = recommendationSystem.getCategoryAverageRating(cat);
                    std::cout << "Kategori: ";
                    switch (cat) {
                    case Category::Fiction: std::cout << "Fiction"; break;
                    case Category::NonFiction: std::cout << "NonFiction"; break;
                    case Category::Science: std::cout << "Science"; break;
                    case Category::History: std::cout << "History"; break;
                    case Category::Philosophy: std::cout << "Philosophy"; break;
                    case Category::Literature: std::cout << "Literature"; break;
                    case Category::Academic: std::cout << "Academic"; break;
                    }
                    std::cout << ", Ortalama Puan: " << avgRating << "\n";
                }
                break;
            }
            }
        }
        else {
            switch (choice) {
            case 1: {
                int id, pageCount, pubYear;
                std::string name, author;

                std::cout << "Kitap ID: ";
                std::cin >> id;
                std::cin.ignore();

                std::cout << "Kitap Adi: ";
                std::getline(std::cin, name);

                std::cout << "Yazar: ";
                std::getline(std::cin, author);

                std::cout << "Sayfa Sayisi: ";
                std::cin >> pageCount;

                std::cout << "Yayin Yili: ";
                std::cin >> pubYear;

                std::cout << "Dil (1: Turkce, 2: Ingilizce): ";
                int langChoice;
                std::cin >> langChoice;
                Language lang = (langChoice == 2) ? Language::English : Language::Turkish;

                std::cout << "Yayinevi Turu (1: Yerli, 2: Yabanci): ";
                int pubTypeChoice;
                std::cin >> pubTypeChoice;
                PublisherType pubType = (pubTypeChoice == 2) ? PublisherType::Foreign : PublisherType::Domestic;

                std::cout << "Yayinevi: ";
                std::cin.ignore();
                std::string publisher;
                std::getline(std::cin, publisher);

                std::cout << "Kategori seciniz:\n";
                std::cout << "1. Fiction\n2. NonFiction\n3. Science\n";
                std::cout << "4. History\n5. Philosophy\n6. Literature\n7. Academic\n";
                int catChoice;
                std::cin >> catChoice;
                Category cat;
                switch (catChoice) {
                case 1: cat = Category::Fiction; break;
                case 2: cat = Category::NonFiction; break;
                case 3: cat = Category::Science; break;
                case 4: cat = Category::History; break;
                case 5: cat = Category::Philosophy; break;
                case 6: cat = Category::Literature; break;
                case 7: cat = Category::Academic; break;
                default: cat = Category::Fiction;
                }

                Book* newBook = bookList.addBook(id, name, author, pageCount, pubYear, lang, pubType, publisher, cat);
                if (newBook != nullptr) {
                    bookTree.insert(newBook, getCurrentDate());
                    recommendationSystem.addBook(newBook);
                    std::cout << "Kitap basariyla eklendi!\n";
                }
                break;
            }
            case 2: {
                std::string name;
                std::cout << "Duzenlenecek kitap adi: ";
                std::getline(std::cin, name);
                bookList.editBook(name);
                break;
            }
            case 3: {
                int id;
                std::cout << "Silinecek kitap ID: ";
                std::cin >> id;
                if (bookList.deleteBook(id)) {
                    std::cout << "Kitap basariyla silindi!\n";
                }
                else {
                    std::cout << "Kitap bulunamadi!\n";
                }
                break;
            }
            case 4:
                bookList.listBooks();
                break;
            case 5: {
                int id;
                std::cout << "Aranacak kitap ID: ";
                std::cin >> id;
                Book* book = bookList.searchBook(id);
                if (book != nullptr) {
                    std::cout << "\nKitap bulundu:\n"
                        << "ID: " << book->getId()
                        << "\nAd: " << book->getTitle()
                        << "\nYazar: " << book->getAuthor()
                        << "\nSayfa: " << book->getPageCount()
                        << "\nYil: " << book->getPublicationYear()
                        << "\nDil: " << (book->getLanguage() == Language::Turkish ? "Turkce" : "Ingilizce")
                        << "\nYayinevi Turu: " << (book->getPublisherType() == PublisherType::Domestic ? "Yerli" : "Yabanci")
                        << "\nYayinevi: " << book->getPublisher() << "\n";
                }
                else {
                    std::cout << "Kitap bulunamadi!\n";
                }
                break;
            }
            case 6:
                bookList.sortByPageCount();
                std::cout << "Kitaplar sayfa sayisina gore siralandi.\n";
                break;
            case 7: {
                std::vector<Book*> oldestBooks = bookList.getOldestFiveBooks();
                if (oldestBooks.empty()) {
                    std::cout << "Listelenecek kitap yok!\n";
                }
                else {
                    std::cout << "\nEn eski 5 kitap:\n";
                    for (Book* book : oldestBooks) {
                        std::cout << "ID: " << book->getId()
                            << "\nAd: " << book->getTitle()
                            << "\nYil: " << book->getPublicationYear()
                            << "\n------------------------\n";
                    }
                }
                break;
            }
            case 8: {
                int id;
                std::string note;
                std::cout << "Hasar notu eklenecek kitap ID: ";
                std::cin >> id;
                std::cin.ignore();
                std::cout << "Hasar notu: ";
                std::getline(std::cin, note);
                if (bookList.addDamageNote(id, note)) {
                    std::cout << "Hasar notu eklendi.\n";
                }
                else {
                    std::cout << "Kitap bulunamadi!\n";
                }
                break;
            }
            case 9:
                bookList.listDamagedBooks();
                break;
            case 10:
                std::cout << "Toplam Kitap Sayisi: " << bookList.getTotalBooks() << "\n";
                break;
            case 11:
                reportList.generateBorrowReport();
                break;
            case 12:
                reportList.generateReturnReport();
                break;
            case 13:
                reportList.listAvailableBooks();
                break;
            default:
                std::cout << "Gecersiz secim!\n";
            }
        }
    }
}

void LibrarySystem::userMenu() {
    while (true) {
        std::cout << "\n+----------------------------------------+\n";
        std::cout << "| Kullanici Girisi                        |\n";
        std::cout << "+----------------------------------------+\n";
        std::cout << "| MODUL 1:                               |\n";
        std::cout << "| 1. Kitaplari Yorumla                  |\n";
        std::cout << "| 2. Kitap Ara                           |\n";
        std::cout << "| 3. Kitap Odunc Al                      |\n";
        std::cout << "| 4. Kitap Iade Et                       |\n";
        std::cout << "| MODUL 2:                               |\n";
        std::cout << "| 5. Koleksiyona Ekle                    |\n";
        std::cout << "| 6. Koleksiyondan Cikar                 |\n";
        std::cout << "| 7. Koleksiyonu Goruntule               |\n";
        std::cout << "| MODUL 3:                               |\n";
        std::cout << "| 8. Talep Islemleri                     |\n";
        std::cout << "| MODUL 4:                               |\n";
        std::cout << "| 9. Kitaplari Filtrele                  |\n";
        std::cout << "| MODUL 5:                               |\n";
        std::cout << "| 10. Kitap Puanla                       |\n";
        std::cout << "| 11. Kategori Bazli Onerileri Gor       |\n";
        std::cout << "| 12. En Yuksek Puanli Kitaplari Gor     |\n";
        std::cout << "| 13. Cikis                              |\n";
        std::cout << "+----------------------------------------+\n";

        int choice;
        std::cout << "Seciminiz: ";
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 8) {
            userQueueMenu();
        }
        else if (choice == 13) {
            return;
        }
        else if (choice >= 10 && choice <= 12) {
            switch (choice) {
            case 10: {
                std::string title;
                std::cout << "Puanlamak istediginiz kitabin adini girin: ";
                std::getline(std::cin, title);

                Book* book = bookList.findBook(title);
                if (book) {
                    int rating;
                    do {
                        std::cout << "Puaninizi girin (1-5): ";
                        std::cin >> rating;
                    } while (rating < 1 || rating > 5);

                    book->addRating(rating);
                    recommendationSystem.updateCategoryRatings(book->getCategory());
                    std::cout << "Puanlama basariyla kaydedildi!\n";
                }
                else {
                    std::cout << "Kitap bulunamadi!\n";
                }
                break;
            }
            case 11: {
                std::cout << "\nKategori seciniz:\n";
                std::cout << "1. Fiction\n2. NonFiction\n3. Science\n";
                std::cout << "4. History\n5. Philosophy\n6. Literature\n7. Academic\n";
                int catChoice;
                std::cin >> catChoice;
                Category cat;
                switch (catChoice) {
                case 1: cat = Category::Fiction; break;
                case 2: cat = Category::NonFiction; break;
                case 3: cat = Category::Science; break;
                case 4: cat = Category::History; break;
                case 5: cat = Category::Philosophy; break;
                case 6: cat = Category::Literature; break;
                case 7: cat = Category::Academic; break;
                default: cat = Category::Fiction;
                }
                auto recommendations = recommendationSystem.getRecommendations(cat);
                std::cout << "\nSeçilen kategorideki en yüksek puanlı kitaplar:\n";
                for (const auto& book : recommendations) {
                    std::cout << "Kitap: " << book->getTitle()
                        << ", Yazar: " << book->getAuthor()
                        << ", Ortalama Puan: " << book->getAverageRating() << "\n";
                }
                break;
            }
            case 12: {
                auto topRated = recommendationSystem.getTopRatedBooks();
                std::cout << "\nEn yüksek puanlı kitaplar:\n";
                for (const auto& book : topRated) {
                    std::cout << "Kitap: " << book->getTitle()
                        << ", Yazar: " << book->getAuthor()
                        << ", Ortalama Puan: " << book->getAverageRating() << "\n";
                }
                break;
            }
            }
        }
        else {
            switch (choice) {
            case 1: {
                int id;
                std::string comment;
                std::cout << "Yorum yapilacak kitabin ID'si: ";
                std::cin >> id;
                std::cin.ignore();

                Book* book = bookList.searchBook(id);
                if (book != nullptr) {
                    std::cout << "Yorumunuz: ";
                    std::getline(std::cin, comment);
                    book->addComment(comment);
                    std::cout << "Yorum basariyla eklendi.\n";
                }
                else {
                    std::cout << "Kitap bulunamadi!\n";
                }
                break;
            }
            case 2: {
                int id;
                std::cout << "Yorumlari listelenecek kitabin ID'si: ";
                std::cin >> id;
                Book* book = bookList.searchBook(id);
                if (book != nullptr) {
                    const std::vector<std::string>& comments = book->getComments();
                    if (comments.empty()) {
                        std::cout << "Bu kitaba henuz yorum yapilmamis.\n";
                    }
                    else {
                        std::cout << "\nKitap Yorumlari:\n";
                        std::cout << "----------------------------------------\n";
                        for (const auto& comment : comments) {
                            std::cout << "- " << comment << "\n";
                        }
                        std::cout << "----------------------------------------\n";
                    }
                }
                else {
                    std::cout << "Kitap bulunamadi!\n";
                }
                break;
            }
            case 3: {
                std::cout << "Koleksiyon olusturuldu.\n";
                break;
            }
            case 4: {
                int id;
                std::cout << "Koleksiyona eklenecek kitabin ID'si: ";
                std::cin >> id;
                Book* book = bookList.searchBook(id);
                if (book != nullptr) {
                    book->setIsInCollection(true);
                    std::cout << "Kitap koleksiyona eklendi.\n";
                }
                else {
                    std::cout << "Kitap bulunamadi!\n";
                }
                break;
            }
            case 5: {
                int id;
                char status;
                std::cout << "Durumu guncellenecek kitabin ID'si: ";
                std::cin >> id;
                Book* book = bookList.searchBook(id);
                if (book != nullptr) {
                    std::cout << "Okundu mu? (E/H): ";
                    std::cin >> status;
                    book->setIsRead(status == 'E' || status == 'e');
                    std::cout << "Kitap durumu guncellendi.\n";
                }
                else {
                    std::cout << "Kitap bulunamadi!\n";
                }
                break;
            }
            case 6: {
                int id;
                std::cout << "Koleksiyondan silinecek kitabin ID'si: ";
                std::cin >> id;
                Book* book = bookList.searchBook(id);
                if (book != nullptr) {
                    if (book->getIsInCollection()) {
                        book->setIsInCollection(false);
                        std::cout << "Kitap koleksiyondan silindi.\n";
                    }
                    else {
                        std::cout << "Bu kitap zaten koleksiyonda degil!\n";
                    }
                }
                else {
                    std::cout << "Kitap bulunamadi!\n";
                }
                break;
            }
            case 7: {
                bool hasBooks = false;
                std::cout << "\nKoleksiyonunuz:\n";
                std::cout << "----------------------------------------\n";
                Book* current = bookList.getHead();
                while (current != nullptr) {
                    if (current->getIsInCollection()) {
                        hasBooks = true;
                        std::cout << "ID: " << current->getId()
                            << "\nBaslik: " << current->getTitle()
                            << "\nYazar: " << current->getAuthor()
                            << "\nOkundu: " << (current->getIsRead() ? "Evet" : "Hayir")
                            << "\n----------------------------------------\n";
                    }
                    current = current->next;
                }
                if (!hasBooks) {
                    std::cout << "Koleksiyonunuzda kitap bulunmamaktadir.\n";
                }
                break;
            }
            case 9: {
                std::cout << "\nKategori seciniz:\n";
                std::cout << "1. Fiction\n2. NonFiction\n3. Science\n";
                std::cout << "4. History\n5. Philosophy\n6. Literature\n7. Academic\n";
                int catChoice;
                std::cin >> catChoice;
                Category cat;
                switch (catChoice) {
                case 1: cat = Category::Fiction; break;
                case 2: cat = Category::NonFiction; break;
                case 3: cat = Category::Science; break;
                case 4: cat = Category::History; break;
                case 5: cat = Category::Philosophy; break;
                case 6: cat = Category::Literature; break;
                case 7: cat = Category::Academic; break;
                default: cat = Category::Fiction;
                }
                bookTree.filterAndListByCategory(cat);
                break;
            }
            default:
                std::cout << "Gecersiz secim!\n";
            }
        }
    }
}

void LibrarySystem::staffQueueMenu() {
    while (true) {
        std::cout << "\n+----------------------------------------+\n";
        std::cout << "| Personel Talep Islemleri               |\n";
        std::cout << "+----------------------------------------+\n";
        std::cout << "| 1. Talep Edilen Kitabi Tedarik Et     |\n";
        std::cout << "| 2. Cikis                              |\n";
        std::cout << "+----------------------------------------+\n";

        int choice;
        std::cout << "Seciminiz: ";
        std::cin >> choice;
        std::cin.ignore();

        switch (choice) {
        case 1: {
            int talepId;
            std::cout << "Tedarik edilecek kitabin Talep ID'si: ";
            std::cin >> talepId;
            std::cin.ignore();

            std::string kitapAdi, yazar;
            if (requestQueue.dequeue(talepId, kitapAdi, yazar)) {
                int id, pageCount, pubYear;

                std::cout << "Yeni Kitap ID: ";
                std::cin >> id;
                std::cout << "Sayfa Sayisi: ";
                std::cin >> pageCount;
                std::cout << "Yayin Yili: ";
                std::cin >> pubYear;

                bookList.addBook(id, kitapAdi, yazar, pageCount, pubYear);
                std::cout << "Kitap kutuphaneye eklendi ve talepten kaldirildi.\n";
            }
            else {
                std::cout << "Talep bulunamadi!\n";
            }
            break;
        }
        case 2:
            return;
        default:
            std::cout << "Gecersiz secim!\n";
        }
    }
}

void LibrarySystem::userQueueMenu() {
    while (true) {
        std::cout << "\n+----------------------------------------+\n";
        std::cout << "| Kullanici Talep Islemleri              |\n";
        std::cout << "+----------------------------------------+\n";
        std::cout << "| 1. Kitap Talep Et                      |\n";
        std::cout << "| 2. Talepleri Listele                   |\n";
        std::cout << "| 3. Akademik Kitap Talep Et             |\n";
        std::cout << "| 4. Cikis                               |\n";
        std::cout << "+----------------------------------------+\n";

        int choice;
        std::cout << "Seciminiz: ";
        std::cin >> choice;
        std::cin.ignore();

        switch (choice) {
        case 1: {
            std::string kitapAdi, yazar;
            std::cout << "Talep edilecek kitap adi: ";
            std::getline(std::cin, kitapAdi);
            std::cout << "Yazar: ";
            std::getline(std::cin, yazar);

            requestQueue.enqueue(kitapAdi, yazar);
            break;
        }
        case 2:
            requestQueue.displayRequests();
            break;
        case 3: {
            std::string kitapAdi, yazar;
            std::cout << "Akademik talep edilecek kitap adi: ";
            std::getline(std::cin, kitapAdi);
            std::cout << "Yazar: ";
            std::getline(std::cin, yazar);

            requestQueue.enqueueWithPriority(kitapAdi, yazar);
            break;
        }
        case 4:
            return;
        default:
            std::cout << "Gecersiz secim!\n";
        }
    }
}

int main() {
    setlocale(LC_ALL, "turkish"); 
    std::locale::global(std::locale("turkish"));
    std::cout.imbue(std::locale("turkish")); 
    std::cin.imbue(std::locale("turkish"));  

    LibrarySystem system;
    system.run();
    return 0;
}