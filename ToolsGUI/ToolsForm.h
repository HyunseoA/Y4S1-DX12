#pragma once

namespace ToolsGUI {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for ToolsForm
	/// </summary>
	public ref class ToolsForm : public System::Windows::Forms::Form
	{
	public:
		ToolsForm(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~ToolsForm()
		{
			if (components)
			{
				delete components;
			}
		}

	protected:
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label5;

	private: System::Windows::Forms::RadioButton^ radioButtonMoveLight;
	private: System::Windows::Forms::RadioButton^ radioButtonCBP;
	private: System::Windows::Forms::RadioButton^ radioButtonMLtC;

	private: System::Windows::Forms::Button^ buttonRLP; // Reset Light Position
	private: System::Windows::Forms::Button^ buttonRCP; // Reset Cube Position
	public: System::Windows::Forms::TrackBar^ trackBarSpecularStrength;
	public: System::Windows::Forms::TrackBar^ trackBarR;
	public: System::Windows::Forms::TrackBar^ trackBarG;
	public: System::Windows::Forms::TrackBar^ trackBarB;

	public: int resetLight = 0;
	public: int resetCube = 0;
	public: int selection = 0; // 
		// 0 = Move Light
		// 1 = Color By Position
		// 2 = Move Light To Cube

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->radioButtonMoveLight = (gcnew System::Windows::Forms::RadioButton());
			this->radioButtonCBP = (gcnew System::Windows::Forms::RadioButton());
			this->radioButtonMLtC = (gcnew System::Windows::Forms::RadioButton());
			this->buttonRLP = (gcnew System::Windows::Forms::Button());
			this->trackBarSpecularStrength = (gcnew System::Windows::Forms::TrackBar());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->trackBarR = (gcnew System::Windows::Forms::TrackBar());
			this->trackBarG = (gcnew System::Windows::Forms::TrackBar());
			this->trackBarB = (gcnew System::Windows::Forms::TrackBar());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->buttonRCP = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trackBarSpecularStrength))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trackBarR))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trackBarG))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trackBarB))->BeginInit();
			this->SuspendLayout();
			// 
			// radioButtonMoveLight
			// 
			this->radioButtonMoveLight->AutoSize = true;
			this->radioButtonMoveLight->Checked = true;
			this->radioButtonMoveLight->Location = System::Drawing::Point(12, 12);
			this->radioButtonMoveLight->Name = L"radioButtonMoveLight";
			this->radioButtonMoveLight->Size = System::Drawing::Size(93, 20);
			this->radioButtonMoveLight->TabIndex = 3;
			this->radioButtonMoveLight->TabStop = true;
			this->radioButtonMoveLight->Text = L"Move Light";
			this->radioButtonMoveLight->UseVisualStyleBackColor = true;
			this->radioButtonMoveLight->CheckedChanged += gcnew System::EventHandler(this, &ToolsForm::radioButtonMoveLight_CheckedChanged);
			// 
			// radioButtonCBP
			// 
			this->radioButtonCBP->AutoSize = true;
			this->radioButtonCBP->Location = System::Drawing::Point(12, 351);
			this->radioButtonCBP->Name = L"radioButtonCBP";
			this->radioButtonCBP->Size = System::Drawing::Size(130, 20);
			this->radioButtonCBP->TabIndex = 4;
			this->radioButtonCBP->TabStop = true;
			this->radioButtonCBP->Text = L"Color By Position";
			this->radioButtonCBP->UseVisualStyleBackColor = true;
			this->radioButtonCBP->CheckedChanged += gcnew System::EventHandler(this, &ToolsForm::radioButtonCBP_CheckedChanged);
			// 
			// radioButtonMLtC
			// 
			this->radioButtonMLtC->AutoSize = true;
			this->radioButtonMLtC->Location = System::Drawing::Point(12, 430);
			this->radioButtonMLtC->Name = L"radioButtonMLtC";
			this->radioButtonMLtC->Size = System::Drawing::Size(148, 20);
			this->radioButtonMLtC->TabIndex = 5;
			this->radioButtonMLtC->TabStop = true;
			this->radioButtonMLtC->Text = L"Move Light To Cube";
			this->radioButtonMLtC->UseVisualStyleBackColor = true;
			this->radioButtonMLtC->CheckedChanged += gcnew System::EventHandler(this, &ToolsForm::radioButtonMLtC_CheckedChanged);
			// 
			// buttonRLP
			// 
			this->buttonRLP->Location = System::Drawing::Point(12, 38);
			this->buttonRLP->Name = L"buttonRLP";
			this->buttonRLP->Size = System::Drawing::Size(185, 23);
			this->buttonRLP->TabIndex = 7;
			this->buttonRLP->Text = L"Reset Light Position";
			this->buttonRLP->UseVisualStyleBackColor = true;
			this->buttonRLP->Click += gcnew System::EventHandler(this, &ToolsForm::buttonRLP_Click);
			// 
			// trackBarSpecularStrength
			// 
			this->trackBarSpecularStrength->Location = System::Drawing::Point(170, 87);
			this->trackBarSpecularStrength->Maximum = 200;
			this->trackBarSpecularStrength->Name = L"trackBarSpecularStrength";
			this->trackBarSpecularStrength->Size = System::Drawing::Size(649, 56);
			this->trackBarSpecularStrength->TabIndex = 8;
			this->trackBarSpecularStrength->Value = 5;
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(29, 149);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(96, 16);
			this->label1->TabIndex = 9;
			this->label1->Text = L"Specular Color";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(29, 87);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(113, 16);
			this->label2->TabIndex = 10;
			this->label2->Text = L"Speuclar Strength";
			// 
			// trackBarR
			// 
			this->trackBarR->Location = System::Drawing::Point(170, 149);
			this->trackBarR->Maximum = 200;
			this->trackBarR->Name = L"trackBarR";
			this->trackBarR->Size = System::Drawing::Size(649, 56);
			this->trackBarR->TabIndex = 11;
			this->trackBarR->Value = 100;
			// 
			// trackBarG
			// 
			this->trackBarG->Location = System::Drawing::Point(170, 211);
			this->trackBarG->Maximum = 200;
			this->trackBarG->Name = L"trackBarG";
			this->trackBarG->Size = System::Drawing::Size(649, 56);
			this->trackBarG->TabIndex = 12;
			this->trackBarG->Value = 100;
			// 
			// trackBarB
			// 
			this->trackBarB->Location = System::Drawing::Point(170, 273);
			this->trackBarB->Maximum = 200;
			this->trackBarB->Name = L"trackBarB";
			this->trackBarB->Size = System::Drawing::Size(649, 56);
			this->trackBarB->TabIndex = 13;
			this->trackBarB->Value = 100;
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(158, 149);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(17, 16);
			this->label3->TabIndex = 14;
			this->label3->Text = L"R";
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(159, 211);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(17, 16);
			this->label4->TabIndex = 15;
			this->label4->Text = L"G";
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(159, 273);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(16, 16);
			this->label5->TabIndex = 16;
			this->label5->Text = L"B";
			// 
			// buttonRCP
			// 
			this->buttonRCP->Location = System::Drawing::Point(12, 377);
			this->buttonRCP->Name = L"buttonRCP";
			this->buttonRCP->Size = System::Drawing::Size(185, 23);
			this->buttonRCP->TabIndex = 17;
			this->buttonRCP->Text = L"Reset Cube Position";
			this->buttonRCP->UseVisualStyleBackColor = true;
			this->buttonRCP->Click += gcnew System::EventHandler(this, &ToolsForm::buttonRCP_Click);
			// 
			// ToolsForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(866, 480);
			this->ControlBox = false;
			this->Controls->Add(this->buttonRCP);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->trackBarB);
			this->Controls->Add(this->trackBarG);
			this->Controls->Add(this->trackBarR);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->trackBarSpecularStrength);
			this->Controls->Add(this->buttonRLP);
			this->Controls->Add(this->radioButtonMLtC);
			this->Controls->Add(this->radioButtonCBP);
			this->Controls->Add(this->radioButtonMoveLight);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedToolWindow;
			this->Name = L"ToolsForm";
			this->Text = L"ToolsForm";
			this->TopMost = true;
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trackBarSpecularStrength))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trackBarR))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trackBarG))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trackBarB))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

private: System::Void radioButtonMoveLight_CheckedChanged(System::Object^ sender, System::EventArgs^ e) 
{
	if (radioButtonMoveLight->Checked) selection = 0;
}
private: System::Void radioButtonCBP_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {
	if (radioButtonCBP->Checked) selection = 1;
}
private: System::Void radioButtonMLtC_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {
	if (radioButtonMLtC->Checked) selection = 2;
}
private: System::Void buttonRLP_Click(System::Object^ sender, System::EventArgs^ e) {
	resetLight = resetLight + 1;
}

private: System::Void buttonRCP_Click(System::Object^ sender, System::EventArgs^ e) {
	resetCube += 1;
}
};
}
