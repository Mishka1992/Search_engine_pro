#include <QCoreApplication>
#include "ConverterJSON.h"
#include "invertedindex.h"
int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    ConverterJSON json;
    InvertedIndex invIndex;
    QVector<QString> doc=json.GetTextDocuments();

    invIndex.UpdateDocumentBase(doc);

    //QVector<QString> reg=json.GetRequests();

    return a.exec();
}
