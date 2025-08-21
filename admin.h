#ifndef ADMIN_H
#define ADMIN_H

typedef struct
{
	char user_name[30];
	char user_pwd[20];

} admin_info;

typedef struct 
{
	unsigned int mid;
	time_t entry_time;
	time_t exit_time;

} entry_record;


void admin_init(void);
void admin_reg(void);
void add_admin(void);
void all_member_check(void);
void entry_records_check(void);
void admin_menu();

#endif



