#ifndef INVERTEDINDEX_H
#define INVERTEDINDEX_H
#include<QString>
#include<QVector>
#include<QMap>
#include<QMutex>
#include<QFuture>
#include<QRegularExpression>
#include <QtConcurrent/QtConcurrent>
using namespace std;
struct Entry {
    size_t doc_id, count;
    // Данный оператор необходим для проведения тестовых сценариев
    bool operator ==(const Entry& other) const {
        return (doc_id == other.doc_id &&
                count == other.count);
    }
};
class InvertedIndex
{
public:
    InvertedIndex()=default;
    /**
* Обновить или заполнить базу документов, по которой
будем совершать поиск
* @param texts_input содержимое документов
*/
    void UpdateDocumentBase(QVector<QString> input_docs);
    /**
* Метод определяет количество вхождений слова word в
загруженной базе документов
* @param word слово,частоту вхождений которого необходим оопределить
* @return возвращает подготовленный список с частотой слов
*/
    QVector<Entry> GetWordCount(const QString& word);
private:
    Entry IndexFile(const QString& content,size_t index,const QString& word);
    QMap<QString, QVector<Entry>> freq_dictionary; //частотный словарь
    QVector<QString> docs; //список содержимого
};

#endif // INVERTEDINDEX_H
