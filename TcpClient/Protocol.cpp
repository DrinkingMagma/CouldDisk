#include "Protocol.h"

// 创建协议数据单元，根据接受到的PDU中信息部分的长度，分配相应内存空间
PDU* mkPDU(uint uiMsgLen)
{
    // PDU实际大小
    uint uiPDULen = sizeof(PDU) + uiMsgLen;

    // 分配内存空间
    PDU* pdu = (PDU*)malloc(uiPDULen);

    if (NULL == pdu)
    {
        exit(EXIT_FAILURE);
    }

    // 将分配的内存区域初始化为零
    memset(pdu, 0, uiPDULen);
    // 初始化PDU及PDU信息部分的长度
    pdu->uiPDULen = uiPDULen;
    pdu->uiMsgLen = uiMsgLen;

    return pdu;
}
