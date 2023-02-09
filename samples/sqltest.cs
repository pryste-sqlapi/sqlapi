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

            /*
            API api = new API();
            try
            {
                //api.setOption("UseAPI", "OLEDB");
                api.setClient(Client.SQLServer);             
            }
            catch (System.Exception x)
            {
                Console.WriteLine("CLIENT ERROR: " + x.Message);
                return (-1);
            }
            */

            Parallel.For(0, 500, index =>
            {
                try
                {
                    Console.WriteLine("Thread #" + index);
                    Connection conn = new Connection();
                    conn.Connect("localhost@test;Encrypt=Optional", "sa", "Java_1970", Client.SQLServer);
                    //conn.Connect("MSSQL22", "sa", "Java_1970");
                    //Console.WriteLine(" connected to: " + conn.ServerVersionString());

                }
                catch (System.Exception x)
                {
                    Console.WriteLine(" error: " + x.Message);
                }
            });

            Console.WriteLine("Done!");

            return 0;
        }
    }

}
