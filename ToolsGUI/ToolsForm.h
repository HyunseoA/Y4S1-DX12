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

	public: System::Windows::Forms::TrackBar^ trackBarY;
	public: System::Windows::Forms::TrackBar^ trackBarV;
	public: System::Windows::Forms::TrackBar^ trackBarU;
	public: System::Windows::Forms::CheckBox^ checkBoxINV;
	public:
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label3;
	public: System::Windows::Forms::Label^ labelY;
	public: System::Windows::Forms::Label^ labelU;
	public: System::Windows::Forms::Label^ labelV;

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
			this->trackBarY = (gcnew System::Windows::Forms::TrackBar());
			this->trackBarV = (gcnew System::Windows::Forms::TrackBar());
			this->trackBarU = (gcnew System::Windows::Forms::TrackBar());
			this->checkBoxINV = (gcnew System::Windows::Forms::CheckBox());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->labelY = (gcnew System::Windows::Forms::Label());
			this->labelU = (gcnew System::Windows::Forms::Label());
			this->labelV = (gcnew System::Windows::Forms::Label());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trackBarY))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trackBarV))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trackBarU))->BeginInit();
			this->SuspendLayout();
			// 
			// trackBarY
			// 
			this->trackBarY->Location = System::Drawing::Point(69, 15);
			this->trackBarY->Maximum = 200;
			this->trackBarY->Name = L"trackBarY";
			this->trackBarY->Size = System::Drawing::Size(446, 56);
			this->trackBarY->TabIndex = 3;
			this->trackBarY->Value = 100;
			this->trackBarY->Scroll += gcnew System::EventHandler(this, &ToolsForm::trackBarY_Scroll);
			// 
			// trackBarV
			// 
			this->trackBarV->Location = System::Drawing::Point(69, 139);
			this->trackBarV->Maximum = 200;
			this->trackBarV->Name = L"trackBarV";
			this->trackBarV->Size = System::Drawing::Size(446, 56);
			this->trackBarV->TabIndex = 4;
			this->trackBarV->Value = 100;
			this->trackBarV->Scroll += gcnew System::EventHandler(this, &ToolsForm::trackBarV_Scroll);
			// 
			// trackBarU
			// 
			this->trackBarU->Location = System::Drawing::Point(69, 77);
			this->trackBarU->Maximum = 200;
			this->trackBarU->Name = L"trackBarU";
			this->trackBarU->Size = System::Drawing::Size(446, 56);
			this->trackBarU->TabIndex = 5;
			this->trackBarU->Value = 100;
			this->trackBarU->Scroll += gcnew System::EventHandler(this, &ToolsForm::trackBarU_Scroll);
			// 
			// checkBoxINV
			// 
			this->checkBoxINV->AutoSize = true;
			this->checkBoxINV->Location = System::Drawing::Point(26, 201);
			this->checkBoxINV->Name = L"checkBoxINV";
			this->checkBoxINV->Size = System::Drawing::Size(73, 20);
			this->checkBoxINV->TabIndex = 6;
			this->checkBoxINV->Text = L"Inverse";
			this->checkBoxINV->UseVisualStyleBackColor = true;
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(23, 24);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(16, 16);
			this->label1->TabIndex = 7;
			this->label1->Text = L"Y";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(23, 87);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(17, 16);
			this->label2->TabIndex = 8;
			this->label2->Text = L"U";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(23, 150);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(16, 16);
			this->label3->TabIndex = 9;
			this->label3->Text = L"V";
			// 
			// labelY
			// 
			this->labelY->AutoSize = true;
			this->labelY->Location = System::Drawing::Point(534, 24);
			this->labelY->Name = L"labelY";
			this->labelY->Size = System::Drawing::Size(40, 16);
			this->labelY->TabIndex = 10;
			this->labelY->Text = L"100%";
			// 
			// labelU
			// 
			this->labelU->AutoSize = true;
			this->labelU->Location = System::Drawing::Point(534, 87);
			this->labelU->Name = L"labelU";
			this->labelU->Size = System::Drawing::Size(40, 16);
			this->labelU->TabIndex = 11;
			this->labelU->Text = L"100%";
			// 
			// labelV
			// 
			this->labelV->AutoSize = true;
			this->labelV->Location = System::Drawing::Point(534, 150);
			this->labelV->Name = L"labelV";
			this->labelV->Size = System::Drawing::Size(40, 16);
			this->labelV->TabIndex = 12;
			this->labelV->Text = L"100%";
			// 
			// ToolsForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(594, 258);
			this->ControlBox = false;
			this->Controls->Add(this->labelV);
			this->Controls->Add(this->labelU);
			this->Controls->Add(this->labelY);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->checkBoxINV);
			this->Controls->Add(this->trackBarU);
			this->Controls->Add(this->trackBarV);
			this->Controls->Add(this->trackBarY);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedToolWindow;
			this->Name = L"ToolsForm";
			this->Text = L"ToolsForm";
			this->TopMost = true;
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trackBarY))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trackBarV))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->trackBarU))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

private: System::Void trackBarY_Scroll(System::Object^ sender, System::EventArgs^ e) {
	labelY->Text = trackBarY->Value + "%";
}
private: System::Void trackBarU_Scroll(System::Object^ sender, System::EventArgs^ e) {
	labelU->Text = trackBarU->Value + "%";
}
private: System::Void trackBarV_Scroll(System::Object^ sender, System::EventArgs^ e) {
	labelV->Text = trackBarV->Value + "%";
}
};
}
