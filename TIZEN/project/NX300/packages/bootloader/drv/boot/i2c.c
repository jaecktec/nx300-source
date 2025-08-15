#include "BoardConfig.h"
#include "delay.h"
#include "typedef.h"
#include "dev_init.h"
#include "i2c.h"
#include "timer.h"
#include "irqs.h"
#include "errno.h"
#include "board_primitive_api.h"

/* Register definitions */
#define DRIME4_I2CCON	(0x00)
#define DRIME4_I2CSTAT	(0x04)
#define DRIME4_I2CADD	(0x08)
#define DRIME4_I2CDS	(0x0C)
#define DRIME4_I2CSTOP	(0x10)

#define DRIME4_I2CCON_IRQCLEAR		(1<<8)
#define DRIME4_I2CCON_ACKEN		(1<<7)
#define DRIME4_I2CCON_TXDIV_16		(0<<6)
#define DRIME4_I2CCON_TXDIV_256		(1<<6)
#define DRIME4_I2CCON_IRQEN		(1<<5)
#define DRIME4_I2CCON_IRQDIS		(0<<5)
#define DRIME4_I2CCON_IRQPEND		(1<<4)	/* Only for READ */
#define DRIME4_I2CCON_SCALE(x)		((x)&15)
#define DRIME4_I2CCON_SCALEMASK		(0xf)

#define DRIME4_I2CSTAT_MASTER_RX	(2<<6)
#define DRIME4_I2CSTAT_MASTER_TX	(3<<6)
#define DRIME4_I2CSTAT_SLAVE_RX		(0<<6)
#define DRIME4_I2CSTAT_SLAVE_TX		(1<<6)
#define DRIME4_I2CSTAT_MODEMASK		(3<<6)

#define DRIME4_I2CSTAT_START		(1<<5)
#define DRIME4_I2CSTAT_BUSBUSY		(1<<5)
#define DRIME4_I2CSTAT_TXRXEN		(1<<4)
#define DRIME4_I2CSTAT_ARBITR		(1<<3)
#define DRIME4_I2CSTAT_ASSLAVE		(1<<2)
#define DRIME4_I2CSTAT_ADDR0		(1<<1)
#define DRIME4_I2CSTAT_LASTBIT		(1<<0)

#define DRIME4_I2CLC_SDA_DELAY0		(0<<0)
#define DRIME4_I2CLC_SDA_DELAY5		(1<<0)
#define DRIME4_I2CLC_SDA_DELAY10	(2<<0)
#define DRIME4_I2CLC_SDA_DELAY15	(3<<0)
#define DRIME4_I2CLC_SDA_DELAY_MASK	(3<<0)

#define DRIME4_I2CSTOP_MASTER_DATA_SFT	(1<<2)
#define DRIME4_I2CSTOP_MASTER_DATA_REL	(1<<1)
#define DRIME4_I2CSTOP_MASTER_CLK_REL	(1<<0)

struct drime4_i2c __wm8994_drime4_i2c = {
	.regs = (void *)DRIME4_PA_I2C_BASE(3),		// CAN_BE_CONFIGURED: wm8994 uses i2c.3
	.irq = IRQ_I2C3,
	.adap = {
		.retries = 2,
	},
	.tx_setup = 50,
};

struct i2c_client __wm8994_i2c_client = {
	.flags = 0,
	.addr = 0x1a,
};


struct drime4_i2c __r2051k02_drime4_i2c = {
	.regs = (void *)DRIME4_PA_I2C_BASE(0),		// CAN_BE_CONFIGURED: wm8994 uses i2c.3
	.irq = IRQ_I2C0,
	.adap = {
		.retries = 2,
	},
	.tx_setup = 50,
};

struct i2c_client __r2051k02_i2c_client = {
	.flags = 0,
	.addr = 0x32,
};


/* drime4_i2c_set_master
 *
 * get the i2c bus for a master transaction
*/

static int drime4_i2c_set_master(struct drime4_i2c *i2c)
{
	unsigned long i2cstat;
	int timeout = 400;

	while (timeout-- > 0) {
		i2cstat = readl(i2c->regs + DRIME4_I2CSTAT);

		if (!(i2cstat & DRIME4_I2CSTAT_BUSBUSY))
			return 0;
		
		m_delay(1);
	}

	return -ETIMEDOUT;
}

/* drime4_i2c_master_complete
 *
 * complete the message and wake up the caller, using the given return code,
 * or zero to mean ok.
*/

static inline void drime4_i2c_master_complete(struct drime4_i2c *i2c, int ret)
{
	dev_dbg(i2c->dev, "master_complete %d\n", ret);

	i2c->msg_ptr = 0;
	i2c->msg = NULL;
	i2c->msg_idx++;
	i2c->msg_num = 0;
	if (ret)
		i2c->msg_idx = ret;
}

static inline void drime4_i2c_enable_irq(struct drime4_i2c *i2c)
{
	unsigned long tmp;

	tmp = readl(i2c->regs + DRIME4_I2CCON);
	writel(tmp | DRIME4_I2CCON_IRQEN, i2c->regs + DRIME4_I2CCON);
}

static inline void drime4_i2c_disable_irq(struct drime4_i2c *i2c)
{
	unsigned long tmp;

	tmp = readl(i2c->regs + DRIME4_I2CCON);
	writel(tmp & ~DRIME4_I2CCON_IRQEN, i2c->regs + DRIME4_I2CCON);
}

static inline void drime4_i2c_enable_ack(struct drime4_i2c *i2c)
{
	unsigned long tmp;

	tmp = readl(i2c->regs + DRIME4_I2CCON);
	writel(tmp | DRIME4_I2CCON_ACKEN, i2c->regs + DRIME4_I2CCON);
}

static inline void drime4_i2c_disable_ack(struct drime4_i2c *i2c)
{
	unsigned long tmp;

	tmp = readl(i2c->regs + DRIME4_I2CCON);
	writel(tmp & ~DRIME4_I2CCON_ACKEN, i2c->regs + DRIME4_I2CCON);
}

static inline void drime4_i2c_clear_irq(void __iomem *base)
{
	unsigned long tmp;

	tmp = readl(base + DRIME4_I2CCON);
	writel(tmp | DRIME4_I2CCON_IRQCLEAR, base + DRIME4_I2CCON);
}

static inline void drime4_i2c_pendclear_irq(struct drime4_i2c *i2c)
{
        unsigned long tmp;

        tmp = readl(i2c->regs + DRIME4_I2CCON);
        tmp &= ~DRIME4_I2CCON_IRQPEND;
        writel(tmp, i2c->regs + DRIME4_I2CCON);
}

static inline int drime4_i2c_ispending_irq(struct drime4_i2c *i2c)
{
        unsigned long tmp;

        tmp = readl(i2c->regs + DRIME4_I2CCON);
	return (tmp & DRIME4_I2CCON_IRQPEND);
}

/* drime4_i2c_message_start
 *
 * put the start of a message onto the bus
*/

static void drime4_i2c_message_start(struct drime4_i2c *i2c,
				      struct i2c_msg *msg)
{
	unsigned int addr = (msg->addr & 0x7f) << 1;
	unsigned long stat;
	unsigned long i2ccon;

	stat = 0;
	stat |=  DRIME4_I2CSTAT_TXRXEN;

	if (msg->flags & I2C_M_RD) {
		stat |= DRIME4_I2CSTAT_MASTER_RX;
		addr |= 1;
	} else
		stat |= DRIME4_I2CSTAT_MASTER_TX;

	if (msg->flags & I2C_M_REV_DIR_ADDR)
		addr ^= 1;

	/* todo - check for wether ack wanted or not */
	drime4_i2c_enable_ack(i2c);

	i2ccon = readl(i2c->regs + DRIME4_I2CCON);
	writel(stat, i2c->regs + DRIME4_I2CSTAT);

	dev_dbg(i2c->dev, "START: %08lx to I2CSTAT, %02x to DS\n", stat, addr);
	writeb(addr, i2c->regs + DRIME4_I2CDS);

	/* delay here to ensure the data byte has gotten onto the bus
	 * before the transaction is started */

	ndelay(i2c->tx_setup);

	dev_dbg(i2c->dev, "i2ccon, %08lx\n", i2ccon);
	writel(i2ccon, i2c->regs + DRIME4_I2CCON);

	stat |= DRIME4_I2CSTAT_START;
	writel(stat, i2c->regs + DRIME4_I2CSTAT);
}

static inline void drime4_i2c_stop(struct drime4_i2c *i2c, int ret)
{
	unsigned long i2cstat = readl(i2c->regs + DRIME4_I2CSTAT);

	dev_dbg(i2c->dev, "STOP\n");

	writel(0x1, i2c->regs + DRIME4_I2CSTOP);

	drime4_i2c_pendclear_irq(i2c);
	/* TODO: Recieve interrupt clear information from Slave */

	/* stop the transfer */
	i2cstat = readl(i2c->regs + DRIME4_I2CSTAT);
	i2cstat &= ~(DRIME4_I2CSTAT_START | DRIME4_I2CSTAT_TXRXEN);
	writel(i2cstat, i2c->regs + DRIME4_I2CSTAT);

	i2c->state = STATE_STOP;

	drime4_i2c_master_complete(i2c, ret);
	drime4_i2c_disable_irq(i2c);
}

/* helper functions to determine the current state in the set of
 * messages we are sending */

/* is_lastmsg()
 *
 * returns TRUE if the current message is the last in the set
*/

static inline int is_lastmsg(struct drime4_i2c *i2c)
{
	return i2c->msg_idx >= (i2c->msg_num - 1);
}

/* is_msglast
 *
 * returns TRUE if we this is the last byte in the current message
*/

static inline int is_msglast(struct drime4_i2c *i2c)
{
	return i2c->msg_ptr == i2c->msg->len-1;
}

/* is_msgend
 *
 * returns TRUE if we reached the end of the current message
*/

static inline int is_msgend(struct drime4_i2c *i2c)
{
	return i2c->msg_ptr >= i2c->msg->len;
}

/* i2c_drime4_irq_nextbyte
 *
 * process an interrupt and work out what to do
 */

static int i2c_drime4_irq_nextbyte(struct drime4_i2c *i2c, unsigned long i2cstat)
{
	unsigned char byte;
	int ret = 0;

	switch (i2c->state) {

	case STATE_IDLE:
		dev_err(i2c->dev, "%s: called in STATE_IDLE\n", __func__);
		goto out;
		break;

	case STATE_STOP:
		dev_err(i2c->dev, "%s: called in STATE_STOP\n", __func__);
		drime4_i2c_disable_irq(i2c);
		goto out_ack;

	case STATE_START:
		/* last thing we did was send a start condition on the
		 * bus, or started a new i2c message
		 */

		if (i2cstat & DRIME4_I2CSTAT_LASTBIT &&
		    !(i2c->msg->flags & I2C_M_IGNORE_NAK)) {
			/* ack was not received... */

			dev_dbg(i2c->dev, "ack was not received\n");
			drime4_i2c_stop(i2c, -ENXIO);
			goto out_ack;
		}

		if (i2c->msg->flags & I2C_M_RD)
			i2c->state = STATE_READ;
		else
			i2c->state = STATE_WRITE;

		/* terminate the transfer if there is nothing to do
		 * as this is used by the i2c probe to find devices. */

		if (is_lastmsg(i2c) && i2c->msg->len == 0) {
			drime4_i2c_stop(i2c, 0);
			goto out_ack;
		}

		if (i2c->state == STATE_READ)
			goto prepare_read;

		/* fall through to the write state, as we will need to
		 * send a byte as well */

	case STATE_WRITE:
		/* we are writing data to the device... check for the
		 * end of the message, and if so, work out what to do
		 */

		if (!(i2c->msg->flags & I2C_M_IGNORE_NAK)) {
			if (i2cstat & DRIME4_I2CSTAT_LASTBIT) {
				dev_dbg(i2c->dev, "WRITE: No Ack\n");

				drime4_i2c_stop(i2c, -ECONNREFUSED);
				goto out_ack;
			}
		}

 retry_write:

		if (!is_msgend(i2c)) {
			byte = i2c->msg->buf[i2c->msg_ptr++];
			writeb(byte, i2c->regs + DRIME4_I2CDS);

			/* delay after writing the byte to allow the
			 * data setup time on the bus, as writing the
			 * data to the register causes the first bit
			 * to appear on SDA, and SCL will change as
			 * soon as the interrupt is acknowledged */

			ndelay(i2c->tx_setup);

		} else if (!is_lastmsg(i2c)) {
			/* we need to go to the next i2c message */

			dev_dbg(i2c->dev, "WRITE: Next Message\n");

			i2c->msg_ptr = 0;
			i2c->msg_idx++;
			i2c->msg++;

			/* check to see if we need to do another message */
			if (i2c->msg->flags & I2C_M_NOSTART) {

				if (i2c->msg->flags & I2C_M_RD) {
					/* cannot do this, the controller
					 * forces us to send a new START
					 * when we change direction */

					drime4_i2c_stop(i2c, -EINVAL);
				}

				goto retry_write;
			} else {
				/* send the new start */
				drime4_i2c_message_start(i2c, i2c->msg);
				i2c->state = STATE_START;
			}

		} else {
			/* send stop */

			drime4_i2c_stop(i2c, 0);
		}
		break;

	case STATE_READ:
		/* we have a byte of data in the data register, do
		 * something with it, and then work out wether we are
		 * going to do any more read/write
		 */

		byte = readb(i2c->regs + DRIME4_I2CDS);
		i2c->msg->buf[i2c->msg_ptr++] = byte;

 prepare_read:
		if (is_msglast(i2c)) {
			/* last byte of buffer */

			if (is_lastmsg(i2c)) {
				writeb(0x04, i2c->regs + DRIME4_I2CSTOP);
				drime4_i2c_disable_ack(i2c);
			}

		} else if (is_msgend(i2c)) {
			/* ok, we've read the entire buffer, see if there
			 * is anything else we need to do */

			if (is_lastmsg(i2c)) {
				/* last message, send stop and complete */
				dev_dbg(i2c->dev, "READ: Send Stop\n");

				drime4_i2c_stop(i2c, 0);
			} else {
				/* go to the next transfer */
				dev_dbg(i2c->dev, "READ: Next Transfer\n");

				i2c->msg_ptr = 0;
				i2c->msg_idx++;
				i2c->msg++;
			}
		}

		break;
	}

	/* acknowlegde the IRQ and get back on with the work */

 out_ack:
	drime4_i2c_pendclear_irq(i2c);
 out:
	return ret;
}


/* drime4_i2c_irq
 *
 * top level IRQ servicing routine
*/

static void drime4_i2c_irq(struct drime4_i2c *i2c)
{
        unsigned long status;
        unsigned long tmp;

        drime4_i2c_clear_irq(i2c);

        status = readl(i2c->regs + DRIME4_I2CSTAT);

        if (status & DRIME4_I2CSTAT_ARBITR) {
                /* deal with arbitration loss */
                dev_err(i2c->dev, "deal with arbitration loss\n");
        }

        if (i2c->state == STATE_IDLE) {
                dev_dbg(i2c->dev, "IRQ: error i2c->state == IDLE\n");

                tmp = readl(i2c->regs + DRIME4_I2CCON);
                tmp &= ~DRIME4_I2CCON_IRQPEND;
                writel(tmp, i2c->regs + DRIME4_I2CCON);
                goto out;
        }

        /* pretty much this leaves us with the fact that we've
         * transmitted or received whatever byte we last sent */

        i2c_drime4_irq_nextbyte(i2c, status);

 out:
	return;
}

/* drime4_i2c_doxfer
 *
 * this starts an i2c transfer
*/

static int drime4_i2c_doxfer(struct drime4_i2c *i2c,
			      struct i2c_msg *msgs, int num)
{
	unsigned long i2cstat, timeout;
	int spins = 20;
	int ret;
	unsigned long orig_ticks;

	if (i2c->suspended)
		return -EIO;

	ret = drime4_i2c_set_master(i2c);
	if (ret != 0) {
		dev_err(i2c->dev, "cannot get bus (error %d)\n", ret);
		ret = -EAGAIN;
		goto out;
	}

	i2c->msg     = msgs;
	i2c->msg_num = num;
	i2c->msg_ptr = 0;
	i2c->msg_idx = 0;
	i2c->state   = STATE_START;

	drime4_i2c_enable_irq(i2c);
	drime4_i2c_message_start(i2c, msgs);

	timeout = jiffies_to_ticks(HZ * 5);
	orig_ticks = __ticks;
	while (1) {
		if (drime4_i2c_ispending_irq(i2c)) {
			drime4_i2c_irq(i2c);
		}

		if (i2c->msg_num == 0)
			break;
		
		if (time_after(__ticks, orig_ticks + timeout))
			break;
	}

	ret = i2c->msg_idx;

	/* ensure the stop has been through the bus */

	dev_dbg(i2c->dev, "waiting for bus idle\n");

	/* first, try busy waiting briefly */
	do {
		i2cstat = readl(i2c->regs + DRIME4_I2CSTAT);
	} while ((i2cstat & DRIME4_I2CSTAT_START) && --spins);

	/* if that timed out sleep */
	if (!spins) {
		m_delay(1);
		i2cstat = readl(i2c->regs + DRIME4_I2CSTAT);
	}

	if (i2cstat & DRIME4_I2CSTAT_START)
		dev_warn(i2c->dev, "timeout waiting for bus idle\n");

 out:
	return ret;
}

/* drime4_i2c_xfer
 *
 * first port of call from the i2c bus code when an message needs
 * transferring across the i2c bus.
*/

static int drime4_i2c_xfer(struct i2c_adapter *adap,
                        struct i2c_msg *msgs, int num)
{
        struct drime4_i2c *i2c = (struct drime4_i2c *)adap->algo_data;
        int retry;
        int ret;

        for (retry = 0; retry < adap->retries; retry++) {

                ret = drime4_i2c_doxfer(i2c, msgs, num);

                if (ret != -EAGAIN) {
                        return ret;
                }

                dev_dbg(i2c->dev, "Retrying transmission (%d)\n", retry);

                udelay(100);
        }

        return -EREMOTEIO;
}

/**
 * i2c_transfer - execute a single or combined I2C message
 * @adap: Handle to I2C bus
 * @msgs: One or more messages to execute before STOP is issued to
 *	terminate the operation; each message begins with a START.
 * @num: Number of messages to be executed.
 *
 * Returns negative errno, else the number of messages executed.
 *
 * Note that there is no requirement that each message be sent to
 * the same slave address, although that is the most common model.
 */
int i2c_transfer(struct i2c_adapter *adap, struct i2c_msg *msgs, int num)
{
	unsigned long orig_ticks;
	int ret, try;

	/* Retry automatically on arbitration loss */
	orig_ticks = __ticks;
	for (ret = 0, try = 0; try <= adap->retries; try++) {
		ret = drime4_i2c_xfer(adap, msgs, num);
		if (ret != -EAGAIN)
			break;
		if (time_after(__ticks, orig_ticks + jiffies_to_ticks(200)))
			break;
	}

	return ret;
}

/**
 * i2c_master_send - issue a single I2C message in master transmit mode
 * @client: Handle to slave device
 * @buf: Data that will be written to the slave
 * @count: How many bytes to write, must be less than 64k since msg.len is u16
 *
 * Returns negative errno, or else the number of bytes written.
 */
int i2c_master_send(const struct i2c_client *client, const char *buf, int count)
{
        int ret;
        struct i2c_adapter *adap = client->adapter;
        struct i2c_msg msg;

        msg.addr = client->addr;
        msg.flags = client->flags & I2C_M_TEN;
        msg.len = count;
        msg.buf = (__u8 *)buf;

        ret = i2c_transfer(adap, &msg, 1);

        /* If everything went ok (i.e. 1 msg transmitted), return #bytes
           transmitted, else error code. */
        return (ret == 1) ? count : ret;
}

/**
 * i2c_master_recv - issue a single I2C message in master receive mode
 * @client: Handle to slave device
 * @buf: Where to store data read from slave
 * @count: How many bytes to read, must be less than 64k since msg.len is u16
 *
 * Returns negative errno, or else the number of bytes read.
 */
int i2c_master_recv(const struct i2c_client *client, char *buf, int count)
{
        struct i2c_adapter *adap = client->adapter;
        struct i2c_msg msg;
        int ret;

        msg.addr = client->addr;
        msg.flags = client->flags & I2C_M_TEN;
        msg.flags |= I2C_M_RD;
        msg.len = count;
        msg.buf = (__u8 *)buf;

        ret = i2c_transfer(adap, &msg, 1);

        /* If everything went ok (i.e. 1 msg transmitted), return #bytes
           transmitted, else error code. */
        return (ret == 1) ? count : ret;
}
