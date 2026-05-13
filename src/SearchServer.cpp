#include "SearchServer.h"

QMutex mtServer;
QVector<QVector<RelativeIndex> > SearchServer::search(const QVector<QString> &queries_input)
{
    QVector<QVector<RelativeIndex>> relatInd;
    if(queries_input.empty())
    {
        return {};
    }
    for(int i=0;i<queries_input.size();i++)
    {
        QFuture<QVector<RelativeIndex>> relInd=QtConcurrent::run(&SearchServer::getRelativeIndex,this,queries_input[i]);
        QVector<pair<size_t, float>> resuilt;

        for(auto &n:relInd)
        {

            for(auto &k : n)
            {
                resuilt.push_back({k.doc_id,k.rank});
            }

        }

        answers.push_back(pair<int,QVector<pair<size_t, float>>>(i+1,resuilt));
        relatInd.push_back(relInd.result());
    }


    return relatInd;
}



QVector<RelativeIndex> SearchServer::getRelativeIndex(const QString &word)
{

}



QVector<QString> SearchServer::getWordRequest(const QString &word)
{

}

