using System.IO.Ports;
namespace SRK___Pulpit
{
    public partial class Form1 : Form
    {
        public Form1()
        {
            InitializeComponent();
            serialPort.NewLine = "\n";
            serialPort.DataReceived += SerialPort_DataReceived;
        }

        private void button1_Click(object sender, EventArgs e)
        {

        }

        private void Form1_Load(object sender, EventArgs e)
        {

        }

        private void button2_Click(object sender, EventArgs e)
        {

        }

        private void panel1_Paint(object sender, PaintEventArgs e)
        {

        }
        private void SerialPort_DataReceived(object sender, SerialDataReceivedEventArgs e)
        {
            try
            {
                // Odczyt pełnej linii i usunięcie znaku '\r'
                string linia = serialPort.ReadLine().Trim();

                // Bezpieczne przekazanie danych do wątku głównego UI
                this.BeginInvoke(new Action(() =>
                {
                    // Tutaj bezpiecznie aktualizujesz kontrolki i parsujesz komendę
                    textBoxLog.AppendText(linia + Environment.NewLine);
                }));
            }
            catch (Exception)
            {
                // Zabezpieczenie na wypadek nagłego odłączenia kabla USB w trakcie odczytu
            }
        }
    }
}
