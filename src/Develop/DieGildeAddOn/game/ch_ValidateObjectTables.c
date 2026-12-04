

void ch_ValidateCharacterTable(void);
void ch_ValidateQueueTable(void);

void ch_ValidateObjectTables(void)
{
	ch_ValidateCharacterTable();
	ch_ValidateQueueTable();
}
