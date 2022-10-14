using System;
using System.Runtime.InteropServices;
using SQLAPI;

namespace sqltest
{
    class sqltest
    {
        static int Main()
        {
            Console.WriteLine("Start!");

            try
            {            
                Connection conn = new Connection();
                conn.Connect("localhost@license", "LICENSE_USER", "LICENSE_USER", Client.MySQL);
                Console.WriteLine("Connected to: " + conn.ServerVersionString());

                Command cmd = new Command(conn, "update t1 set f2=:1, f3=:2");

                FileStream fsBlobRead = new FileStream("d:\\todos.exe", FileMode.Open);
                BinaryReader brBlob = new BinaryReader(fsBlobRead);

                FileStream fsClobRead = new FileStream("d:\\regwizard.log", FileMode.Open);
                BinaryReader brClob = new BinaryReader(fsClobRead);

                cmd.Param(1).setAsBLob(brBlob, 2048 * 10000);
                cmd.Param(2).setAsCLob(brClob, 2048 * 10000);

                cmd.Execute();

                cmd.setCommandText("select f2, f3 from t1");
                cmd.Execute();
                cmd.Field(1).setManualReader();
                
                while (cmd.FetchNext())
                {
                    FileStream fsBlobWrite = new FileStream("d:\\data.bin", FileMode.Create);
                    BinaryWriter bw = new BinaryWriter(fsBlobWrite);
                    cmd.Field(1).ReadLongOrLob(bw, 2048 * 10000);
                    fsBlobWrite.Close();

                    FileStream fsClobWrite = new FileStream("d:\\data.txt", FileMode.Create);
                    BinaryWriter cw = new BinaryWriter(fsClobWrite);
                    cmd.Field(2).ReadLongOrLob(cw, 2048 * 10000);
                    fsClobWrite.Close();
                }

            } catch(System.Exception x) {
                Console.WriteLine("ERROR: " + x.Message);
            }

            Console.WriteLine("Done!");

          return 0;
        }
    }

}
