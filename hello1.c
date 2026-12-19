/*
 * Copyright (c) 2017, GlobalLogic Ukraine LLC
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *    This product includes software developed by the GlobalLogic.
 * 4. Neither the name of the GlobalLogic nor the
 *    names of its contributors may be used to endorse or promote products
 *    derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY GLOBALLOGIC UKRAINE LLC ``AS IS`` AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL GLOBALLOGIC UKRAINE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include <linux/init.h>
#include <linux/ktime.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/slab.h>
#include "hello1.h"

#define HELLO_FAIL_CALL 3U

MODULE_AUTHOR("Serhii Popovych <serhii.popovych@globallogic.com>");
MODULE_DESCRIPTION("Hello1 module exporting print_hello() with timing list");
MODULE_LICENSE("Dual BSD/GPL");

struct hello_entry {
	struct list_head list;
	ktime_t time_before;
	ktime_t time_after;
};

static LIST_HEAD(hello_list);
static unsigned int call_num;

noinline int print_hello(void)
{
	struct hello_entry *entry;
	ktime_t t_before, t_after;

	call_num++;

	entry = kmalloc(sizeof(*entry), GFP_KERNEL);
	if (call_num == HELLO_FAIL_CALL)
		entry = NULL;

	t_before = ktime_get();
	pr_info("Hello, world!\n");
	t_after = ktime_get();

	/* Forced NULL dereference on HELLO_FAIL_CALL to trigger an OOPS */
	entry->time_before = t_before;
	entry->time_after = t_after;

	INIT_LIST_HEAD(&entry->list);
	list_add_tail(&entry->list, &hello_list);

	return 0;
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("hello1 module initialized\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_entry *entry, *tmp;
	unsigned int idx = 0;

	list_for_each_entry_safe(entry, tmp, &hello_list, list) {
		s64 elapsed_ns = ktime_to_ns(ktime_sub(entry->time_after,
						       entry->time_before));

		pr_info("Print #%u duration: %lld ns\n",
			idx++, (long long)elapsed_ns);
		list_del(&entry->list);
		kfree(entry);
	}

	pr_info("hello1 module exited\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
