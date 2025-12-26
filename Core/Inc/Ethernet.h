
#ifndef _SOCKET_H_
#define _SOCKET_H_
#include <stdint.h>
#define SOCK_ANY_PORT_NUM  0xC000
#define W5300						  5300
#define _WIZCHIP_                     W5300

#define _WIZCHIP_IO_MODE_NONE_         0x0000
#define _WIZCHIP_IO_MODE_BUS_          0x0100 /**< Bus interface mode */
#define _WIZCHIP_IO_MODE_SPI_          0x0200 /**< SPI interface mode */

#define _WIZCHIP_IO_MODE_BUS_DIR_      (_WIZCHIP_IO_MODE_BUS_ + 1) /**< BUS interface mode for direct  */
#define _WIZCHIP_IO_MODE_BUS_INDIR_    (_WIZCHIP_IO_MODE_BUS_ + 2) /**< BUS interface mode for indirect */

#define _WIZCHIP_IO_MODE_SPI_VDM_      (_WIZCHIP_IO_MODE_SPI_ + 1) /**< SPI interface mode for variable length data*/
#define _WIZCHIP_IO_MODE_SPI_FDM_      (_WIZCHIP_IO_MODE_SPI_ + 2) /**< SPI interface mode for fixed length data mode*/
#define _WIZCHIP_IO_MODE_SPI_5500_     (_WIZCHIP_IO_MODE_SPI_ + 3) /**< SPI interface mode for fixed length data mode*/
#define _WIZCHIP_ID_                 "W5300\0"
#define _WIZCHIP_IO_MODE_           _WIZCHIP_IO_MODE_BUS_DIR_
#define _WIZCHIP_IO_BUS_WIDTH_       16

#define _WIZCHIP_IO_BASE_				0x00000000	// for 5100S IND // not mentioned base address because its updated in read/write routines as per stm32

#define _WIZCHIP_SOCK_NUM_   8
#define SOCKET                uint8_t  ///< SOCKET type define for legacy driver

#define SOCK_OK               1        ///< Result is OK about socket process.
#define SOCK_BUSY             0        ///< Socket is busy on processing the operation. Valid only Non-block IO Mode.
#define SOCK_FATAL            -1000    ///< Result is fatal error about socket process.

#define SOCK_ERROR            0
#define SOCKERR_SOCKNUM       (SOCK_ERROR - 1)     ///< Invalid socket number
#define SOCKERR_SOCKOPT       (SOCK_ERROR - 2)     ///< Invalid socket option
#define SOCKERR_SOCKINIT      (SOCK_ERROR - 3)     ///< Socket is not initialized or SIPR is Zero IP address when Sn_MR_TCP
#define SOCKERR_SOCKCLOSED    (SOCK_ERROR - 4)     ///< Socket unexpectedly closed.
#define SOCKERR_SOCKMODE      (SOCK_ERROR - 5)     ///< Invalid socket mode for socket operation.
#define SOCKERR_SOCKFLAG      (SOCK_ERROR - 6)     ///< Invalid socket flag
#define SOCKERR_SOCKSTATUS    (SOCK_ERROR - 7)     ///< Invalid socket status for socket operation.
#define SOCKERR_ARG           (SOCK_ERROR - 10)    ///< Invalid argument.
#define SOCKERR_PORTZERO      (SOCK_ERROR - 11)    ///< Port number is zero
#define SOCKERR_IPINVALID     (SOCK_ERROR - 12)    ///< Invalid IP address
#define SOCKERR_TIMEOUT       (SOCK_ERROR - 13)    ///< Timeout occurred
#define SOCKERR_DATALEN       (SOCK_ERROR - 14)    ///< Data length is zero or greater than buffer max size.
#define SOCKERR_BUFFER        (SOCK_ERROR - 15)    ///< Socket buffer is not enough for data communication.

#define SOCKFATAL_PACKLEN     (SOCK_FATAL - 1)     ///< Invalid packet length. Fatal Error.

/*
 * SOCKET FLAG
 */
#define SF_ETHER_OWN           (Sn_MR_MFEN)        ///< In @ref Sn_MR_MACRAW, Receive only the packet as broadcast, multicast and own packet
#define SF_IGMP_VER2           (Sn_MR_MC)          ///< In @ref Sn_MR_UDP with \ref SF_MULTI_ENABLE, Select IGMP version 2.
#define SF_TCP_NODELAY         (Sn_MR_ND)          ///< In @ref Sn_MR_TCP, Use to nodelayed ack.
#define SF_MULTI_ENABLE        (Sn_MR_MULTI)       ///< In @ref Sn_MR_UDP, Enable multicast mode.



//A201505 : For W5300
#if _WIZCHIP_ == 5300
   #define SF_TCP_ALIGN		     0x02			   ///< Valid only \ref Sn_MR_TCP and W5300, refer to \ref Sn_MR_ALIGN
#endif

#define SF_IO_NONBLOCK           0x01              ///< Socket nonblock io mode. It used parameter in \ref socket().

/*
 * UDP & MACRAW Packet Infomation
 */
#define PACK_FIRST               0x80              ///< In Non-TCP packet, It indicates to start receiving a packet. (When W5300, This flag can be applied)
#define PACK_REMAINED            0x01              ///< In Non-TCP packet, It indicates to remain a packet to be received. (When W5300, This flag can be applied)
#define PACK_COMPLETED           0x00              ///< In Non-TCP packet, It indicates to complete to receive a packet. (When W5300, This flag can be applied)
//A20150601 : For Integrating with W5300
#define PACK_FIFOBYTE            0x02              ///< Valid only W5300, It indicate to have read already the Sn_RX_FIFOR.

/////////////////////////////
// SOCKET CONTROL & OPTION //
/////////////////////////////
#define SOCK_IO_BLOCK         0  ///< Socket Block IO Mode in @ref setsockopt().
#define SOCK_IO_NONBLOCK      1  ///< Socket Non-block IO Mode in @ref setsockopt().


#define _WIZCHIP_SN_BASE_  (0x0200)
#define _WIZCHIP_SN_SIZE_  (0x0040)


#define WIZCHIP_CREG_BLOCK      	      0x00   ///< Common register block
#define WIZCHIP_SREG_BLOCK(N)    	   (_WIZCHIP_SN_BASE_+ _WIZCHIP_SN_SIZE_*N) ///< Socket N register block

#define WIZCHIP_OFFSET_INC(ADDR, N)    (ADDR + N) ///< Increase offset address


#define _W5300_IO_BASE_     _WIZCHIP_IO_BASE_

// Common Registers
#define MR              (_WIZCHIP_IO_BASE_)
#define IR              (_W5300_IO_BASE_ + 0x02)
#define _IMR_             (_W5300_IO_BASE_ + 0x04)
#define SHAR            (_W5300_IO_BASE_ + 0x08)
#define GAR             (_W5300_IO_BASE_ + 0x10)
#define SUBR            (_W5300_IO_BASE_ + 0x14)
#define SIPR            (_W5300_IO_BASE_ + 0x18)
#define _RTR_          (_W5300_IO_BASE_ + 0x1C)
#define _RCR_           (_W5300_IO_BASE_ + 0x1E)
#define TMS01R          (_W5300_IO_BASE_ + 0x20)
#define TMS23R          (TMS01R + 2)
#define TMS45R          (TMS01R + 4)
#define TMS67R          (TMS01R + 6)
#define TMSR0           TMS01R
#define TMSR1           (TMSR0 + 1)
#define TMSR2           (TMSR0 + 2)
#define TMSR3           (TMSR0 + 3)
#define TMSR4           (TMSR0 + 4)
#define TMSR5           (TMSR0 + 5)
#define TMSR6           (TMSR0 + 6)
#define TMSR7           (TMSR0 + 7)
#define RMS01R          (_W5300_IO_BASE_ + 0x28)
#define RMS23R          (RMS01R + 2)
#define RMS45R          (RMS01R + 4)
#define RMS67R          (RMS01R + 6)
#define RMSR0           RMS01R
#define RMSR1           (RMSR0 + 1)
#define RMSR2           (RMSR0 + 2)
#define RMSR3           (RMSR0 + 3)
#define RMSR4           (RMSR0 + 4)
#define RMSR5           (RMSR0 + 5)
#define RMSR6           (RMSR0 + 6)
#define RMSR7           (RMSR0 + 7)
#define MTYPER          (_W5300_IO_BASE_ + 0x30)
#define PATR            (_W5300_IO_BASE_ + 0x32)
#define PTIMER          (_W5300_IO_BASE_ + 0x36)
#define PMAGICR         (_W5300_IO_BASE_ + 0x38)
#define PSIDR           (_W5300_IO_BASE_ + 0x3C)
#define PDHAR           (_W5300_IO_BASE_ + 0x40)
#define UIPR            (_W5300_IO_BASE_ + 0x48)
#define UPORTR          (_W5300_IO_BASE_ + 0x4C)
#define FMTUR           (_W5300_IO_BASE_ + 0x4E)
#define Pn_BRDYR(n)     (_W5300_IO_BASE_ + 0x60 + n*4)
#define Pn_BDPTHR(n)    (_W5300_IO_BASE_ + 0x60 + n*4 + 2)
#define IDR             (_W5300_IO_BASE_ + 0xFE)
#define VERSIONR        IDR
//Socket Specific Registers
#define Sn_MR(n)        (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x00)
#define Sn_CR(n)        (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x02)
#define Sn_IMR(n)       (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x04)
#define Sn_IR(n)        (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x06)
#define Sn_SSR(n)       (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x08)
#define Sn_SR(n)        Sn_SSR(n)   ///< For Compatible ioLibrary. Refer to @ref Sn_SSR(n)
#define Sn_PORTR(n)     (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x0A)
#define Sn_PORT(n)      Sn_PORTR(n)       ///< For compatible ioLibrary. Refer to @ref Sn_PORTR(n).
#define Sn_DHAR(n)      (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x0C)
#define Sn_DPORTR(n)    (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x12)
#define Sn_DPORT(n)     Sn_DPORTR(n)    ///< For compatible ioLibrary. Refer to \ref Sn_DPORTR.
#define Sn_DIPR(n)      (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x14)
#define Sn_MSSR(n)      (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x18)
#define Sn_KPALVTR(n)   (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x1A)
#define Sn_PROTOR(n)    Sn_KPALVTR(n)
#define Sn_TOSR(n)      (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x1C)
#define Sn_TOS(n)       Sn_TOSR(n)  ///< For compatible ioLibrary. Refer to Sn_TOSR
#define Sn_TTLR(n)      (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x1E)
#define Sn_TTL(n)       Sn_TTLR(n)  ///< For compatible ioLibrary. Refer to Sn_TTLR
#define Sn_TX_WRSR(n)		(_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x20)
#define Sn_TX_FSR(n)       (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x0024)
#define Sn_RX_RSR(n)       (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x0028)
#define Sn_FRAGR(n)        (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x002C)
#define Sn_FRAG(n)         Sn_FRAGR(n)
#define Sn_TX_FIFOR(n)     (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x2E)
#define Sn_RX_FIFOR(n)     (_W5300_IO_BASE_ + WIZCHIP_SREG_BLOCK(n) + 0x30)


/************************************/
/* The bit of MR regsiter defintion */
/************************************/
#define MR_DBW             (1 << 15)            /**< Data bus width bit of \ref MR. Read Only. (0 : 8Bit, 1 : 16Bit)*/
#define MR_MPF             (1 << 14)            /**< Mac layer pause frame bit of \ref MR. (0 : Disable, 1 : Enable)*/
#define MR_WDF(X)          ((X & 0x07) << 11)   /**< Write data fetch time bit of  \ref MR. Fetch Data from DATA bus after PLL_CLK * MR_WDF[2:0]*/
#define MR_RDH             (1 << 10)            /**< Read data hold time bit of \ref MR. Hold Data on DATA bus during 2 * PLL_CLK after CS high*/
#define MR_FS              (1 << 8)             /**< FIFO swap bit of \ref MR. Swap MSB & LSB of \ref Sn_TX_FIFOR & Sn_RX_FIFOR (0 : No swap, 1 : Swap) */
#define MR_RST             (1 << 7)             /**< S/W reset bit of \ref MR. (0 : Normal Operation,  1 : Reset (automatically clear after reset))*/
#define MR_MT              (1 << 5)             /**< Memory test bit of \ref MR. (0 : Normal, 1 : Internal Socket memory write & read Test)*/
#define MR_PB              (1 << 4)             /**< Ping block bit of \ref MR. (0 : Unblock, 1 : Block)*/
#define MR_PPPoE           (1 << 3)             /**< PPPoE bit of \ref MR. (0 : No use PPPoE, 1: Use PPPoE)*/
#define MR_DBS             (1 << 2)             /**< Data bus swap of \ref MR. Valid only 16bit mode (0 : No swap, 1 : Swap)*/
#define MR_IND             (1 << 0)             /**< Indirect mode bit of \ref MR. (0 : Direct mode, 1 : Indirect mode) */


/************************************/
/* The bit of IR regsiter definition */
/************************************/
#define IR_IPCF            (1 << 7)             /**< IP conflict bit of \ref IR. To clear, Write the bit to '1'. */
#define IR_DPUR            (1 << 6)             /**< Destination port unreachable bit of \ref IR. To clear, Write the bit to '1'. */
#define IR_PPPT            (1 << 5)             /**< PPPoE terminate bit of \ref IR. To clear, Write the bit to '1'. */
#define IR_FMTU            (1 << 4)             /**< Fragment MTU bit of IR. To clear, Write the bit to '1'. */
#define IR_SnINT(n)        (0x01 << n)          /**< SOCKETn interrupt occurrence bit of \ref IR. To clear, Clear \ref Sn_IR*/

/*****************************************/
/* The bit of Pn_BRDYR regsiter definition*/
/*****************************************/
#define Pn_PEN             (1 << 7)             /**< PIN 'BRDYn' enable bit of Pn_BRDYR. */
#define Pn_MT              (1 << 6)             /**< PIN memory type bit of Pn_BRDYR. */
#define Pn_PPL             (1 << 5)             /**< PIN Polarity bit of Pn_BRDYR. */
#define Pn_SN(n)           ((n & 0x07) << 0)    /**< What socket to monitor. */


/***************************************/
/* The bit of Sn_MR regsiter definition */
/***************************************/
#define Sn_MR_ALIGN        (1 << 8)
#define Sn_MR_MULTI        (1 << 7)
#define Sn_MR_MF           (1 << 6)
#define Sn_MR_IGMPv        (1 << 5)
#define Sn_MR_MC           Sn_MR_IGMPv
#define Sn_MR_ND           (1 << 5)
#define Sn_MR_CLOSE        0x00
#define Sn_MR_TCP          0x01
#define Sn_MR_UDP          0x02
#define Sn_MR_IPRAW        0x03
#define Sn_MR_MACRAW       0x04
#define Sn_MR_PPPoE        0x05                 /**< Protocol bits of \ref Sn_MR. */
#define SOCK_STREAM        Sn_MR_TCP            /**< For Berkeley Socket API, Refer to @ref Sn_MR_TCP */
#define SOCK_DGRAM         Sn_MR_UDP            /**< For Berkeley Socket API, Refer to @ref Sn_MR_UDP */



/******************************/
/* The values of CR definition */
/******************************/
#define Sn_CR_OPEN         0x01
#define Sn_CR_LISTEN       0x02
#define Sn_CR_CONNECT      0x04
#define Sn_CR_DISCON       0x08
#define Sn_CR_CLOSE        0x10
#define Sn_CR_SEND         0x20
#define Sn_CR_SEND_MAC     0x21
#define Sn_CR_SEND_KEEP    0x22
#define Sn_CR_RECV         0x40                 /**< RECV command value of \ref Sn_CR */
#define Sn_CR_PCON         0x23                 /**< PPPoE connection begins by transmitting PPPoE discovery packet. Refer to \ref Sn_CR */
#define Sn_CR_PDISCON      0x24                 /**< Closes PPPoE connection. Refer to \ref Sn_CR */
#define Sn_CR_PCR          0x25                 /**< In each phase, it transmits REQ message. Refer to \ref Sn_CR */
#define Sn_CR_PCN          0x26                 /**< In each phase, it transmits NAK message. Refer to \ref Sn_CR */
#define Sn_CR_PCJ          0x27                 /**< In each phase, it transmits REJECT message. Refer to \ref Sn_CR */


/*********************************/
/* The values of Sn_IR definition */
/*********************************/
#define Sn_IR_PRECV        0x80                 /**< It is set in the case that option data which is not supported is received. Refer to \ref Sn_IR */
#define Sn_IR_PFAIL        0x40                 /**< It is set in the case that PAP authentication is failed. Refer to \ref Sn_IR */
#define Sn_IR_PNEXT        0x20                 /**< It is set in the case that the phase is changed during PPPoE connection process. \ref Sn_IR */
#define Sn_IR_SENDOK       0x10                 /**< It is set when SEND command is completed. Refer to \ref Sn_IR */
#define Sn_IR_TIMEOUT      0x08                 /**< It is set when ARPTO or TCPTO is occured.  Refer to \ref Sn_IR */
#define Sn_IR_RECV         0x04                 /**< It is set whenever data is received from a peer.  Refer to \ref Sn_IR */
#define Sn_IR_DISCON       0x02                 /**< It is set when FIN or FIN/ACK packet is received from a peer.  Refer to \ref Sn_IR */
#define Sn_IR_CON          0x01                 /**< It is set one time when the connection is successful and then @ref Sn_SR is changed to @ref SOCK_ESTABLISHED. */

/**********************************/
/* The values of Sn_SSR definition */
/**********************************/
#define SOCK_CLOSED        0x00
#define SOCK_ARP           0x01                 /**< ARP-request is transmitted in order to acquire destination hardware address. */
#define SOCK_INIT          0x13
#define SOCK_LISTEN        0x14
#define SOCK_SYNSENT       0x15
#define SOCK_SYNRECV       0x16
#define SOCK_ESTABLISHED   0x17
#define SOCK_FIN_WAIT      0x18
#define SOCK_CLOSING       0x1A
#define SOCK_TIME_WAIT     0x1B
#define SOCK_CLOSE_WAIT    0x1C
#define SOCK_LAST_ACK      0x1D
#define SOCK_UDP           0x22
#define SOCK_IPRAW         0x32
#define SOCK_MACRAW        0x42                 /**< SOCKET0 is open as MACRAW mode. */
#define SOCK_PPPoE         0x5F                 /**< SOCKET0 is open as PPPoE mode. */

/* IP PROTOCOL */
#define IPPROTO_IP                   0        //< Dummy for IP
#define IPPROTO_ICMP                 1        //< Control message protocol
#define IPPROTO_IGMP                 2        //< Internet group management protocol
#define IPPROTO_GGP                  3        //< Gateway^2 (deprecated)
#define IPPROTO_TCP                  6        //< TCP
#define IPPROTO_PUP                  12       //< PUP
#define IPPROTO_UDP                  17       //< UDP
#define IPPROTO_IDP                  22       //< XNS idp
#define IPPROTO_ND                   77       //< UNOFFICIAL net disk protocol
#define IPPROTO_RAW                  255      //< Raw IP packet



/* prototypes */
uint16_t  getIDR(uint8_t module);
int32_t send_data_udp(uint8_t module, uint8_t sn, uint8_t * buf, uint16_t len, uint8_t * addr, uint16_t port);
uint8_t Eth_set_sourceIP(uint8_t module, uint8_t *sipr);
uint8_t Eth_set_DestinationIP(uint8_t module, uint8_t sn,  uint8_t *dipr);
uint8_t Eth_set_DestinationPort(uint8_t module, uint8_t sn,  uint16_t port);
uint8_t Eth_set_retry_param(uint8_t module, uint16_t Time_Interval, uint8_t count);
uint16_t Eth_setMTYPER(uint16_t module, uint16_t mtype);
uint8_t Eth_set_MACaddress(uint8_t module, uint8_t *mac_addr);
uint8_t Eth_set_subnetmask(uint8_t module, uint8_t *addr_array);
uint8_t  Eth_set_gateway(uint8_t module, uint8_t *addr_array);
uint8_t  Eth_Sock_setMR(uint8_t module, uint8_t sn, uint16_t mode );
uint8_t  Eth_Sock_setPort(uint8_t module, uint8_t sn, uint16_t port );
uint8_t  Eth_Sock_setCommandReg(uint8_t module, uint8_t sn, uint16_t cr );
uint8_t  Eth_Sock_setCommandReg(uint8_t module, uint8_t sn, uint16_t cr );
uint8_t  Eth_Sock_setInterruptReg(uint8_t module, uint8_t sn, uint16_t ir );
uint8_t  Eth_Sock_getCommandReg(uint8_t module, uint8_t sn );
uint8_t  Eth_Sock_getStatusReg(uint8_t module, uint8_t sn );
uint16_t  Eth_Sock_getInterruptReg(uint8_t module, uint8_t sn );
uint8_t Eth_get_sourceIP(uint8_t module, uint8_t *sipr);
uint16_t  Eth_Sock_getModeReg(uint8_t module, uint8_t sn );
int8_t Eth_Sock_close(uint8_t module, uint8_t sn);
int8_t  Eth_Sock_Init(uint8_t module, uint8_t sn, uint8_t protocol, uint16_t port, uint8_t flag);
int8_t Eth_Sock_Listen(uint8_t module, uint8_t sn);
uint8_t Eth_Sock_getTMSReg(uint8_t module, uint8_t sn);
void  Eth_Sock_setTMSReg(uint8_t module, uint8_t sn,uint8_t tmsr);
void  Eth_Sock_setRMSReg(uint8_t module, uint8_t sn,uint8_t rmsr);
uint8_t  Eth_Sock_setTXWRSReg(uint8_t module, uint8_t sn, uint16_t txwrs );
uint32_t  Eth_Sock_getTXFSR(uint8_t module, uint8_t sn);
void Eth_Sock_sendData(uint8_t module, uint8_t sn, uint8_t *wizdata, uint32_t len);
int32_t Eth_send(uint8_t module, uint8_t sn, uint8_t * buf, uint16_t len);
int32_t Eth_Send_Data (uint8_t module, uint8_t sock, uint8_t *data, uint16_t no_of_bytes);
uint8_t Eth_Sock_getRmsreg(uint8_t module, uint8_t sn);
uint32_t Eth_get_RX_RSR(uint8_t module,uint8_t sn);
void wiznet_recv_data(uint8_t module, uint8_t sn, uint8_t *wizdata, uint32_t len);
int32_t Eth_Receive(uint8_t module, uint8_t sn, uint8_t * buf, uint16_t len);
int32_t Eth_Receive_Data (uint8_t module, uint8_t sock, uint8_t *buf, uint16_t no_of_bytes_to_be_received);
int8_t Eth_sock_connect(uint8_t module, uint8_t sn, uint8_t * addr, uint16_t port);
uint8_t Eth_Sock_getTMSReg(uint8_t module, uint8_t sn);
uint32_t  Eth_Sock_getTXFSR(uint8_t module, uint8_t sn);
int8_t Eth_sock_connect(uint8_t module, uint8_t sn, uint8_t * addr, uint16_t port);
int8_t Eth_sock_disconnect(uint8_t module, uint8_t sn);

#endif   // _SOCKET_H_
