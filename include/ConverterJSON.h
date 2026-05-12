#ifndef CONVERTERJSON_H
#define CONVERTERJSON_H
#include<QVector>
#include<QJsonDocument>
#include<QJsonArray>
#include<QJsonObject>
#include<QFile>
#include<QCoreApplication>
#include<QDir>
using namespace std;
class ConverterJSON
{
public:
    ConverterJSON();
    /**
* Метод получения содержимого файлов
* @return Возвращает список ссодержимым файлов перечисленных
* в config.json
*/

    QVector<QString> GetTextDocuments();
    /**
* Метод считывает поле max_responses для определения предельного
* количества ответов на один запрос
* @return
*/
    int GetResponsesLimit();
    /**
* Метод получения запросов из файла requests.json
* @return возвращает список запросов из файла requests.json
*/
    QVector<QString> GetRequests();
    /**
* Положить в файл answers.json результаты поисковых запросов
*/
    void putAnswers(QVector<pair<int,QVector<pair<size_t, float>>>> answers);
private:
    // Получаем путь к директории, где лежит .exe или бинарник
    QString appDir = QCoreApplication::applicationDirPath();


};

#endif // CONVERTERJSON_H
