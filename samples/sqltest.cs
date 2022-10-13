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

                Command cmd = new Command(conn, "select * from t1 where f1=:1 and f2=:2");
                cmd.Param(1).setAsDateTime(DateTime.Now);
                cmd.Param(2).setAsNumeric(new Decimal(1.11));

                Decimal x = cmd.Param(2).asNumeric();

                Console.WriteLine("P1 = " + cmd.Param(1).asString());
                Console.WriteLine("P2 = " + cmd.Param(2).asString());

                cmd.Execute();
                while(cmd.FetchNext())
                {

                }

            } catch(System.Exception x) {
                Console.WriteLine("ERROR: " + x.Message);
            }

            Console.WriteLine("Done!");

          return 0;
        }
    }

}
