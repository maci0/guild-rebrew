/* Rows map a stat or title key to favor adjustments for nine office groups. */
/* SIZE 0x28 */
struct OfficeFavorRow {
	int key;
	float favor_by_office_group[9];
};

__declspec(selectany) const struct OfficeFavorRow amt_OfficeFavorAdjustmentsByStat[15] = {
	{11, {0.0f, -3.0f, -5.0f, -3.0f, -8.0f, -8.0f, -12.0f, 0.0f, -15.0f}},
	{12, {0.0f, -3.0f, -5.0f, -3.0f, -8.0f, -8.0f, -12.0f, 0.0f, -15.0f}},
	{13, {0.0f, -3.0f, -3.0f, -3.0f, -5.0f, -10.0f, -10.0f, 0.0f, -15.0f}},
	{14, {0.0f, -5.0f, -5.0f, -5.0f, -8.0f, -12.0f, -12.0f, 0.0f, -15.0f}},
	{1, {0.0f, 5.0f, 5.0f, 5.0f, 5.0f, 3.0f, 0.0f, 0.0f, -15.0f}},
	{2, {0.0f, 5.0f, 5.0f, 5.0f, 5.0f, 3.0f, 0.0f, 0.0f, -15.0f}},
	{3, {0.0f, 5.0f, 5.0f, 5.0f, 5.0f, 3.0f, 0.0f, 0.0f, -15.0f}},
	{15, {0.0f, 5.0f, 5.0f, 5.0f, 5.0f, 3.0f, 0.0f, 0.0f, -15.0f}},
	{7, {0.0f, 3.0f, 3.0f, -5.0f, -8.0f, 10.0f, 0.0f, 0.0f, -15.0f}},
	{4, {0.0f, 3.0f, 5.0f, 5.0f, 0.0f, -5.0f, -5.0f, 0.0f, -15.0f}},
	{8, {0.0f, 5.0f, -5.0f, 5.0f, 5.0f, -5.0f, -5.0f, 0.0f, -15.0f}},
	{6, {0.0f, 5.0f, 0.0f, -5.0f, 0.0f, -12.0f, -5.0f, 0.0f, -15.0f}},
	{5, {0.0f, 5.0f, 0.0f, 0.0f, 0.0f, -10.0f, -5.0f, 0.0f, -15.0f}},
	{9, {0.0f, 5.0f, 5.0f, 5.0f, 0.0f, -10.0f, -10.0f, 0.0f, -15.0f}},
	{10, {0.0f, 5.0f, 10.0f, 5.0f, 5.0f, 5.0f, 5.0f, 0.0f, -15.0f}},
};

__declspec(selectany) const int amt_OfficeFavorStatRowCount = 15;

__declspec(selectany) const struct OfficeFavorRow amt_OfficeFavorAdjustmentsByTitle[5] = {
	{35, {-15.0f, -10.0f, -10.0f, -10.0f, 0.0f, -5.0f, 0.0f, 0.0f, 0.0f}},
	{36, {-15.0f, -10.0f, -10.0f, -10.0f, -5.0f, 0.0f, 0.0f, 0.0f, 0.0f}},
	{37, {-15.0f, -10.0f, -10.0f, -10.0f, -5.0f, -5.0f, 0.0f, 0.0f, 0.0f}},
	{39, {-20.0f, -15.0f, -15.0f, -15.0f, -10.0f, -5.0f, -5.0f, 0.0f, 0.0f}},
	{38, {-20.0f, -15.0f, -15.0f, -15.0f, -5.0f, -10.0f, -5.0f, 0.0f, 0.0f}},
};

__declspec(selectany) const int amt_OfficeFavorTitleRowCount = 5;

__declspec(selectany) const float amt_OfficePayLawMultipliers[5] =
	{1.100000023841858f, 1.0499999523162842f, 1.0f, 0.949999988079071f, 0.8999999761581421f};
